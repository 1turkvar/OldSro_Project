#pragma once
#include <windows.h>

// Phase 22 foundation: lightweight Win32 worker-thread pool for independent CPU animation
// pose jobs (e.g. CAniMixer bone hierarchy updates). C++03 / VC++ 2005 SP1 compatible.
// Never issue IDirect3DDevice9 calls from worker callbacks.
namespace AnimJobPool
{
    enum
    {
        MAX_WORKERS = 4,
        MAX_JOBS = 256
    };

    typedef void (*JobFn)(void* context, unsigned index);

    struct Job
    {
        JobFn fn;
        void* context;
        unsigned index;
    };

    class Pool
    {
        CRITICAL_SECTION m_lock;
        HANDLE m_wakeEvent;
        HANDLE m_doneEvent;
        HANDLE m_threads[MAX_WORKERS];
        Job m_jobs[MAX_JOBS];
        unsigned m_workerCount;
        unsigned m_head;
        unsigned m_tail;
        unsigned m_queued;
        unsigned m_inFlight;
        bool m_stopping;
        bool m_lockReady;

        static DWORD WINAPI WorkerProc(LPVOID param)
        {
            Pool* self = static_cast<Pool*>(param);
            if (!self)
                return 0;
            for (;;)
            {
                Job job;
                bool hasJob = false;
                EnterCriticalSection(&self->m_lock);
                if (self->m_queued > 0)
                {
                    job = self->m_jobs[self->m_head];
                    self->m_head = (self->m_head + 1) % MAX_JOBS;
                    --self->m_queued;
                    ++self->m_inFlight;
                    hasJob = true;
                }
                else if (self->m_stopping)
                {
                    LeaveCriticalSection(&self->m_lock);
                    break;
                }
                LeaveCriticalSection(&self->m_lock);

                if (hasJob)
                {
                    if (job.fn)
                        job.fn(job.context, job.index);
                    EnterCriticalSection(&self->m_lock);
                    if (self->m_inFlight > 0)
                        --self->m_inFlight;
                    if (self->m_queued == 0 && self->m_inFlight == 0 && self->m_doneEvent)
                        SetEvent(self->m_doneEvent);
                    LeaveCriticalSection(&self->m_lock);
                }
                else
                {
                    WaitForSingleObject(self->m_wakeEvent, 16);
                }
            }
            return 0;
        }

    public:
        Pool()
            : m_wakeEvent(NULL)
            , m_doneEvent(NULL)
            , m_workerCount(0)
            , m_head(0)
            , m_tail(0)
            , m_queued(0)
            , m_inFlight(0)
            , m_stopping(false)
            , m_lockReady(false)
        {
            for (unsigned i = 0; i < MAX_WORKERS; ++i)
                m_threads[i] = NULL;
        }

        ~Pool()
        {
            Shutdown();
        }

        bool Start(unsigned requestedWorkers)
        {
            Shutdown();
            if (requestedWorkers == 0)
                return true;
            if (requestedWorkers > MAX_WORKERS)
                requestedWorkers = MAX_WORKERS;

            InitializeCriticalSection(&m_lock);
            m_lockReady = true;
            m_wakeEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
            m_doneEvent = CreateEventA(NULL, TRUE, TRUE, NULL);
            if (!m_wakeEvent || !m_doneEvent)
            {
                Shutdown();
                return false;
            }
            m_stopping = false;
            m_head = m_tail = m_queued = m_inFlight = 0;
            for (unsigned i = 0; i < requestedWorkers; ++i)
            {
                m_threads[i] = CreateThread(NULL, 0, &Pool::WorkerProc, this, 0, NULL);
                if (!m_threads[i])
                {
                    Shutdown();
                    return false;
                }
                ++m_workerCount;
            }
            return true;
        }

        bool Enqueue(JobFn fn, void* context, unsigned index)
        {
            if (!fn || !m_lockReady || m_workerCount == 0)
                return false;
            bool accepted = false;
            EnterCriticalSection(&m_lock);
            if (!m_stopping && m_queued < MAX_JOBS)
            {
                Job& slot = m_jobs[m_tail];
                slot.fn = fn;
                slot.context = context;
                slot.index = index;
                m_tail = (m_tail + 1) % MAX_JOBS;
                ++m_queued;
                if (m_doneEvent)
                    ResetEvent(m_doneEvent);
                accepted = true;
            }
            LeaveCriticalSection(&m_lock);
            if (accepted && m_wakeEvent)
                SetEvent(m_wakeEvent);
            return accepted;
        }

        void WaitAll()
        {
            if (!m_lockReady || m_workerCount == 0)
                return;
            for (;;)
            {
                EnterCriticalSection(&m_lock);
                const bool idle = (m_queued == 0 && m_inFlight == 0);
                LeaveCriticalSection(&m_lock);
                if (idle)
                    break;
                if (m_wakeEvent)
                    SetEvent(m_wakeEvent);
                if (m_doneEvent)
                    WaitForSingleObject(m_doneEvent, 16);
                else
                    Sleep(0);
            }
        }

        void Shutdown()
        {
            if (m_lockReady)
            {
                EnterCriticalSection(&m_lock);
                m_stopping = true;
                LeaveCriticalSection(&m_lock);
                if (m_wakeEvent)
                {
                    for (unsigned i = 0; i < m_workerCount; ++i)
                        SetEvent(m_wakeEvent);
                }
            }
            for (unsigned i = 0; i < m_workerCount; ++i)
            {
                if (m_threads[i])
                {
                    WaitForSingleObject(m_threads[i], INFINITE);
                    CloseHandle(m_threads[i]);
                    m_threads[i] = NULL;
                }
            }
            m_workerCount = 0;
            if (m_wakeEvent)
            {
                CloseHandle(m_wakeEvent);
                m_wakeEvent = NULL;
            }
            if (m_doneEvent)
            {
                CloseHandle(m_doneEvent);
                m_doneEvent = NULL;
            }
            if (m_lockReady)
            {
                DeleteCriticalSection(&m_lock);
                m_lockReady = false;
            }
            m_head = m_tail = m_queued = m_inFlight = 0;
            m_stopping = false;
        }

        unsigned WorkerCount() const { return m_workerCount; }
    };
}
