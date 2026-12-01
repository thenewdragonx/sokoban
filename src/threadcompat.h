#pragma once
#include <atomic>
#include <memory>
#include <thread>
#include <type_traits>
#include <utility>
#include <functional>
#include <tuple>

// Cooperative cancellation independent of libc++ jthread availability.
namespace soko {
class stop_source;
class stop_token {
    friend class stop_source;
    std::shared_ptr<std::atomic<bool>> state;
    explicit stop_token(std::shared_ptr<std::atomic<bool>> s) noexcept : state(std::move(s)) {}
public:
    stop_token() noexcept = default;
    bool stop_requested() const noexcept { return state && state->load(std::memory_order_acquire); }
};
class stop_source {
    std::shared_ptr<std::atomic<bool>> state;
public:
    stop_source() : state(std::make_shared<std::atomic<bool>>(false)) {}
    explicit stop_source(std::nullptr_t) noexcept {}
    stop_token get_token() const noexcept { return stop_token(state); }
    bool request_stop() noexcept { return state && !state->exchange(true, std::memory_order_acq_rel); }
};
class jthread {
    stop_source source{nullptr};
    std::thread worker;
    void finish() noexcept { if (joinable()) { request_stop(); join(); } }
public:
    jthread() noexcept = default;
    template<class F, class... A> requires (!std::is_same_v<std::remove_cvref_t<F>, jthread>)
    explicit jthread(F&& f, A&&... a) : source(), worker(
        [token=source.get_token(), fn=std::decay_t<F>(std::forward<F>(f)),
         args=std::tuple<std::decay_t<A>...>(std::forward<A>(a)...)]() mutable {
            std::apply([&](auto&&... values) {
                if constexpr (std::is_invocable_v<decltype(fn), stop_token, decltype(values)...>)
                    std::invoke(std::move(fn), token, std::forward<decltype(values)>(values)...);
                else std::invoke(std::move(fn), std::forward<decltype(values)>(values)...);
            }, std::move(args));
        }) {}
    jthread(const jthread&) = delete;
    jthread& operator=(const jthread&) = delete;
    jthread(jthread&&) noexcept = default;
    jthread& operator=(jthread&& other) noexcept {
        if (this != &other) { finish(); source=std::move(other.source); worker=std::move(other.worker); }
        return *this;
    }
    ~jthread() { finish(); }
    bool joinable() const noexcept { return worker.joinable(); }
    void join() { worker.join(); }
    bool request_stop() noexcept { return source.request_stop(); }
    stop_token get_stop_token() const noexcept { return source.get_token(); }
};
}
