#pragma once
#include <windows.h>
#include "RenderSnapshot.h"

// Phase 27 (4b.1) foundation: dedicated single-consumer render thread wrapper for D3D9.
// C++03 / VC++ 2005 SP1 compatible.
// Important: Without D3DCREATE_MULTITHREADED, the thread that creates/resets IDirect3DDevice9
// must own ALL device calls. Only submit work here once the owning subsystem has been decoupled
// through RenderSnapshot commands (no direct g_RStateMgr.m_pDevice access from the game thread).
namespace RenderThread
{
    enum
    {
        QUEUE_CAPACITY = 64
    };

    typedef void (*TaskFn)(void* context);

    struct Task
    {
        TaskFn fn;
        void* context;
    };

    class Runner
    {
        CRITICAL_SECTION m_lock;
        HANDLE m_wakeEvent;
        HANDLE m_idleEvent;
        HANDLE m_thread;
        DWORD m_threadId;
        DWORD m_deviceOwnerId;
        Task m_queue[QUEUE_CAPACITY];
        unsigned m_head;
        unsigned m_tail;
        unsigned m_queued;
        bool m_busy;
        bool m_stopping;
        bool m_lockReady;

        static DWORD WINAPI ThreadProc(LPVOID param)
        {
            Runner* self = static_cast<Runner*>(param);
            if (!self)
                return 0;
            for (;;)
            {
                Task task;
                bool hasTask = false;
                EnterCriticalSection(&self->m_lock);
                if (self->m_queued > 0)
                {
                    task = self->m_queue[self->m_head];
                    self->m_head = (self->m_head + 1) % QUEUE_CAPACITY;
                    --self->m_queued;
                    self->m_busy = true;
                    hasTask = true;
                }
                else if (self->m_stopping)
                {
                    LeaveCriticalSection(&self->m_lock);
                    break;
                }
                LeaveCriticalSection(&self->m_lock);

                if (hasTask)
                {
                    if (task.fn)
                        task.fn(task.context);
                    EnterCriticalSection(&self->m_lock);
                    self->m_busy = false;
                    if (self->m_queued == 0 && self->m_idleEvent)
                        SetEvent(self->m_idleEvent);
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
        Runner()
            : m_wakeEvent(NULL)
            , m_idleEvent(NULL)
            , m_thread(NULL)
            , m_threadId(0)
            , m_deviceOwnerId(0)
            , m_head(0)
            , m_tail(0)
            , m_queued(0)
            , m_busy(false)
            , m_stopping(false)
            , m_lockReady(false)
        {
        }

        ~Runner()
        {
            Shutdown();
        }

        void SetDeviceOwnerThread(DWORD threadId)
        {
            m_deviceOwnerId = threadId;
        }

        bool OwnsDevice() const
        {
            return m_deviceOwnerId != 0 && GetCurrentThreadId() == m_deviceOwnerId;
        }

        bool IsRunning() const
        {
            return m_thread != NULL;
        }

        DWORD ThreadId() const
        {
            return m_threadId;
        }

        bool Start()
        {
            Shutdown();
            InitializeCriticalSection(&m_lock);
            m_lockReady = true;
            m_wakeEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
            m_idleEvent = CreateEventA(NULL, TRUE, TRUE, NULL);
            if (!m_wakeEvent || !m_idleEvent)
            {
                Shutdown();
                return false;
            }
            m_head = m_tail = m_queued = 0;
            m_busy = false;
            m_stopping = false;
            m_thread = CreateThread(NULL, 0, &Runner::ThreadProc, this, 0, &m_threadId);
            if (!m_thread)
            {
                Shutdown();
                return false;
            }
            return true;
        }

        bool Submit(TaskFn fn, void* context)
        {
            if (!fn || !m_thread || !m_lockReady)
                return false;
            bool accepted = false;
            EnterCriticalSection(&m_lock);
            if (!m_stopping && m_queued < QUEUE_CAPACITY)
            {
                m_queue[m_tail].fn = fn;
                m_queue[m_tail].context = context;
                m_tail = (m_tail + 1) % QUEUE_CAPACITY;
                ++m_queued;
                if (m_idleEvent)
                    ResetEvent(m_idleEvent);
                accepted = true;
            }
            LeaveCriticalSection(&m_lock);
            if (accepted && m_wakeEvent)
                SetEvent(m_wakeEvent);
            return accepted;
        }

        void WaitIdle()
        {
            if (!m_thread || !m_lockReady)
                return;
            for (;;)
            {
                EnterCriticalSection(&m_lock);
                const bool idle = (!m_busy && m_queued == 0);
                LeaveCriticalSection(&m_lock);
                if (idle)
                    break;
                if (m_wakeEvent)
                    SetEvent(m_wakeEvent);
                if (m_idleEvent)
                    WaitForSingleObject(m_idleEvent, 16);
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
                    SetEvent(m_wakeEvent);
            }
            if (m_thread)
            {
                WaitForSingleObject(m_thread, INFINITE);
                CloseHandle(m_thread);
                m_thread = NULL;
                m_threadId = 0;
            }
            if (m_wakeEvent)
            {
                CloseHandle(m_wakeEvent);
                m_wakeEvent = NULL;
            }
            if (m_idleEvent)
            {
                CloseHandle(m_idleEvent);
                m_idleEvent = NULL;
            }
            if (m_lockReady)
            {
                DeleteCriticalSection(&m_lock);
                m_lockReady = false;
            }
            m_head = m_tail = m_queued = 0;
            m_busy = false;
            m_stopping = false;
        }
    };

    inline Runner& Current()
    {
        static Runner instance;
        return instance;
    }
}
