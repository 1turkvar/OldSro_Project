#ifndef OLDSRO_COMMON_SAFE_MEMORY_H
#define OLDSRO_COMMON_SAFE_MEMORY_H

#include <stddef.h>
#include <stdlib.h>

// For ordinary scalar new only. Never adopt a pool allocation or a borrowed pointer.
template<class T>
class ScopedPtr
{
public:
    explicit ScopedPtr(T* p = NULL) : ptr_(p) {}
    ~ScopedPtr() { reset(); }

    T* get() const { return ptr_; }
    T* operator->() const { return ptr_; }
    T& operator*() const { return *ptr_; }

    T* release()
    {
        T* old = ptr_;
        ptr_ = NULL;
        return old;
    }

    void reset(T* p = NULL)
    {
        typedef char CompleteType[sizeof(T) ? 1 : -1];
        (void)sizeof(CompleteType);
        if (ptr_ == p)
            return;
        T* old = ptr_;
        ptr_ = p;
        delete old;
    }

private:
    ScopedPtr(const ScopedPtr&);
    ScopedPtr& operator=(const ScopedPtr&);
    T* ptr_;
};

// For new T[n] only. The element type must match the allocation exactly.
template<class T>
class ScopedArray
{
public:
    explicit ScopedArray(T* p = NULL) : ptr_(p) {}
    ~ScopedArray() { reset(); }

    T* get() const { return ptr_; }
    T& operator[](size_t i) const { return ptr_[i]; }

    T* release()
    {
        T* old = ptr_;
        ptr_ = NULL;
        return old;
    }

    void reset(T* p = NULL)
    {
        typedef char CompleteType[sizeof(T) ? 1 : -1];
        (void)sizeof(CompleteType);
        if (ptr_ == p)
            return;
        T* old = ptr_;
        ptr_ = p;
        delete[] old;
    }

private:
    ScopedArray(const ScopedArray&);
    ScopedArray& operator=(const ScopedArray&);
    T* ptr_;
};

// Non-owning. Construct SafeSpan<const T> for read-only elements.
template<class T>
class SafeSpan
{
public:
    SafeSpan() : ptr_(NULL), count_(0) {}
    SafeSpan(T* p, size_t count) : ptr_(p), count_(count)
    {
        if (!p && count)
            abort();
    }

    template<size_t N>
    explicit SafeSpan(T (&items)[N]) : ptr_(items), count_(N) {}

    T* data() const { return ptr_; }
    size_t size() const { return count_; }
    bool empty() const { return count_ == 0; }
    bool contains(size_t i) const { return i < count_; }
    T* try_get(size_t i) const { return contains(i) ? ptr_ + i : NULL; }

    T& operator[](size_t i) const
    {
#if defined(SRO_MEMORY_CHECKS) || defined(_DEBUG) || !defined(NDEBUG)
        if (!contains(i))
            abort();
#endif
        return ptr_[i];
    }

private:
    T* ptr_;
    size_t count_;
};

#endif
