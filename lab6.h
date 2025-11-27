#pragma once
#include <coroutine>
#include <exception>

using namespace std;

struct Task;

struct Task 
{
    struct promise_type 
    {
        coroutine_handle<> return_context = nullptr;

        struct FinalAwaiter 
        {
            bool await_ready() noexcept 
            {
                return false; 
            }
            coroutine_handle<> await_suspend(coroutine_handle<promise_type> h) noexcept 
            {
                auto target = h.promise().return_context;
                return target ? target : noop_coroutine();
            }
            void await_resume() noexcept {}
        };

        Task get_return_object() 
        {
            return Task{ coroutine_handle<promise_type>::from_promise(*this) };
        }
        suspend_always initial_suspend() 
        {
            return {}; 
        }
        FinalAwaiter final_suspend() noexcept 
        {
            return {}; 
        }
        void return_void() {}
        void unhandled_exception() 
        {
            terminate(); 
        }
    };

    coroutine_handle<promise_type> handle;

    Task(coroutine_handle<promise_type> h) : handle(h) {}
    Task(const Task&) = delete;
    Task(Task&& other) noexcept : handle(other.handle) { other.handle = nullptr; }
    ~Task() 
    {
        if (handle) handle.destroy(); 
    }
};

struct Dispatcher 
{
    int value;
    Task& workerA;
    Task& workerB;

    bool await_ready() { return false; }

    coroutine_handle<> await_suspend(coroutine_handle<> generatorHandle) 
    {
        auto prepare_worker = [&](Task& t) 
            {
            t.handle.promise().return_context = generatorHandle;
            return t.handle;
            };

        if (value == 0 || (value > 0 && value % 2 == 0)) 
        {
            return prepare_worker(workerA);
        }
        else 
        {
            return prepare_worker(workerB);
        }
    }
    void await_resume() {}
};

struct ReturnToGenerator 
{
    bool await_ready() 
    {
        return false; 
    }
    coroutine_handle<> await_suspend(coroutine_handle<Task::promise_type> self) 
    {
        return self.promise().return_context;
    }
    void await_resume() {}
};

struct StartBarrier 
{
    bool await_ready() 
    {
        return false; 
    }
    void await_suspend(coroutine_handle<>) {}
    void await_resume() {}
};