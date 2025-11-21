#pragma once
#include <coroutine>
#include <stdexcept>
#ifdef DEMO
#include <iostream>
#endif

class FiniteGenerator
{
public:
    struct promise_type;
    using handle = std::coroutine_handle<promise_type>;

    bool in_progress() { return coro and !coro.done(); }
    bool move_next()
    {
        return in_progress() ? (coro.resume(), !coro.done()) : false;
    }

    int current_value() const { return coro.promise().result; }

    int current_value_safety() const
    {
        if (coro)
            return coro.promise().result;
        throw std::runtime_error("coroutine is destroyed");
    }
    operator bool() const noexcept { return bool(coro); }

    struct promise_type
    {
        int result = 0;
        void unhandled_exception() { std::terminate(); }
        auto initial_suspend() { return std::suspend_always{}; }
        auto final_suspend() noexcept { return std::suspend_always{}; }
        auto yield_value(int value)
        {
            result = value;
            return std::suspend_always{};
        }
        void return_void()
        {
#ifdef DEMO
            std::cout << " at finish ";
#endif
        }
        auto get_return_object()
        {
            return FiniteGenerator{handle::from_promise(*this)};
        }
    };

    FiniteGenerator(FiniteGenerator const &) = delete;
    FiniteGenerator &operator=(FiniteGenerator const &) = delete;
    FiniteGenerator(FiniteGenerator &&other) : coro(other.coro) { other.coro = nullptr; }
    ~FiniteGenerator()
    {
        if (coro)
            coro.destroy();
    }

private:
    FiniteGenerator(handle h) : coro(h) {}
    handle coro;
};
