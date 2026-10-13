module;
#include <rstd/macro.hpp>

export module wasmto.futures;

import rstd;
import wasmto;

using namespace rstd::prelude;

namespace wasmto::futures::abi
{

extern "C" {
#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
[[clang::import_module("wasmto"), clang::import_name("__wasmto_runtime_promise_subscribe")]]
#endif
auto subscribe_promise(rstd::uint32_t promise, rstd::uint32_t state) noexcept -> rstd::uint32_t;

#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
[[clang::import_module("wasmto"), clang::import_name("__wasmto_runtime_promise_cancel")]]
#endif
void cancel_promise(rstd::uint32_t token) noexcept;

#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
[[clang::import_module("wasmto"), clang::import_name("__wasmto_runtime_queue_microtask")]]
#endif
void queue_microtask(rstd::uint32_t task) noexcept;
}

} // namespace wasmto::futures::abi

namespace wasmto::futures
{

struct PromiseState {
    using CompleteFn = void (*)(PromiseState*, u32) noexcept;

    CompleteFn                resolve;
    CompleteFn                reject;
    Option<rstd::task::Waker> waker;
    u32                       subscription {};
    bool                      completed { false };
};

template<typename T>
struct TypedPromiseState {
    PromiseState               base;
    Option<Result<T, JsError>> outcome;
};

template<typename T>
auto value_from_handle(u32 handle) -> T {
    if constexpr (rstd::mtp::same_as<T, JsValue>) {
        return JsValue::from_raw(handle);
    } else {
        return T::from_raw(handle);
    }
}

template<typename T>
void resolve_state(PromiseState* base, u32 handle) noexcept {
    auto* state = reinterpret_cast<TypedPromiseState<T>*>(base);
    state->outcome.insert(Ok<T, JsError>(value_from_handle<T>(handle)));
    base->completed    = true;
    base->subscription = u32 {};
    if (base->waker.is_some()) (*base->waker).wake_by_ref();
}

template<typename T>
void reject_state(PromiseState* base, u32 handle) noexcept {
    auto* state = reinterpret_cast<TypedPromiseState<T>*>(base);
    state->outcome.insert(Err<JsError, T>(JsError(JsValue::from_raw(handle))));
    base->completed    = true;
    base->subscription = u32 {};
    if (base->waker.is_some()) (*base->waker).wake_by_ref();
}

auto state_address(PromiseState* state) noexcept -> u32 {
    return u32(static_cast<rstd::uint32_t>(reinterpret_cast<rstd::uintptr_t>(state)));
}

export template<typename T>
class JsFuture {
public:
    using Output = Result<T, JsError>;

    explicit JsFuture(Promise<T> promise)
        : promise_(rstd::move(promise)),
          state_(Box<TypedPromiseState<T>>::make(TypedPromiseState<T> {
              .base =
                  PromiseState {
                      .resolve = &resolve_state<T>,
                      .reject  = &reject_state<T>,
                  },
          })) {}

    JsFuture(const JsFuture&)                    = delete;
    auto operator=(const JsFuture&) -> JsFuture& = delete;
    JsFuture(JsFuture&& other) noexcept
        : promise_(rstd::move(other.promise_)),
          state_(rstd::move(other.state_)),
          owns_state_(rstd::exchange(other.owns_state_, false)) {}

    auto operator=(JsFuture&& other) noexcept -> JsFuture& {
        if (this == rstd::addressof(other)) return *this;
        cancel();
        promise_    = rstd::move(other.promise_);
        state_      = rstd::move(other.state_);
        owns_state_ = rstd::exchange(other.owns_state_, false);
        return *this;
    }

    ~JsFuture() { cancel(); }

    auto poll(mut_ref<JsFuture> self, rstd::task::Context& context) -> rstd::task::Poll<Output> {
        auto& state = *self->state_.get();
        if (state.outcome.is_some()) {
            state.base.waker = None();
            return rstd::task::Poll<Output>::Ready(rstd::move(state.outcome.take()).unwrap());
        }
        state.base.waker = Some(context.waker().clone());
        if (state.base.subscription == u32 {}) {
            state.base.subscription = u32(
                abi::subscribe_promise(self->promise_.raw().to_primitive(),
                                       state_address(rstd::addressof(state.base)).to_primitive()));
        }
        return rstd::task::Poll<Output>::Pending();
    }

private:
    void cancel() noexcept {
        if (! owns_state_) return;
        auto& base = state_.get()->base;
        if (! base.completed && base.subscription != u32 {}) {
            abi::cancel_promise(base.subscription.to_primitive());
        }
    }

    Promise<T>                promise_;
    Box<TypedPromiseState<T>> state_;
    bool                      owns_state_ { true };
};

export template<typename T>
auto from_promise(Promise<T> promise) -> JsFuture<T> {
    return JsFuture<T>(rstd::move(promise));
}

struct TaskState {
    using RunFn  = void (*)(TaskState*) noexcept;
    using DropFn = void (*)(TaskState*) noexcept;

    RunFn  run;
    DropFn drop;
    bool   queued { false };
    bool   polling { false };
    bool   wake_requested { false };
};

auto task_address(TaskState* task) noexcept -> u32 {
    return u32(static_cast<rstd::uint32_t>(reinterpret_cast<rstd::uintptr_t>(task)));
}

void schedule(TaskState* task) noexcept {
    if (task->polling) {
        task->wake_requested = true;
        return;
    }
    if (task->queued) return;
    task->queued = true;
    abi::queue_microtask(task_address(task).to_primitive());
}

auto clone_task_waker(voidp data) noexcept -> rstd::task::RawWaker;
void wake_task(voidp data) noexcept {
    schedule(static_cast<TaskState*>(data));
}
void drop_task_waker(voidp) noexcept {
}

inline const rstd::task::RawWakerVTable TASK_WAKER_VTABLE {
    &clone_task_waker,
    &wake_task,
    &wake_task,
    &drop_task_waker,
};

auto clone_task_waker(voidp data) noexcept -> rstd::task::RawWaker {
    return rstd::task::RawWaker::from_raw_parts(data, rstd::addressof(TASK_WAKER_VTABLE));
}

template<typename F>
struct Task {
    TaskState base;
    F         future;

    explicit Task(F&& value)
        : base(TaskState {
              .run  = &run_task,
              .drop = &drop_task,
          }),
          future(rstd::move(value)) {}

    static void run_task(TaskState* base) noexcept {
        auto* self           = reinterpret_cast<Task*>(base);
        base->queued         = false;
        base->polling        = true;
        base->wake_requested = false;
        auto waker    = rstd::task::Waker::from_raw_parts(base, rstd::addressof(TASK_WAKER_VTABLE));
        auto context  = rstd::task::Context::from_waker(waker);
        auto result   = rstd::future::poll(self->future, context);
        base->polling = false;
        if (result.is_ready()) {
            base->drop(base);
            return;
        }
        if (base->wake_requested) schedule(base);
    }

    static void drop_task(TaskState* base) noexcept {
        auto raw = mut_ptr<Task>::from_raw_parts(reinterpret_cast<Task*>(base));
        static_cast<void>(Box<Task>::from_raw(raw));
    }
};

export template<typename F>
void spawn(F future)
    requires Impled<rstd::mtp::rm_cvf<F>, rstd::future::Future<rstd::future::future_output_t<F>>>
{
    auto  task = Box<Task<rstd::mtp::rm_cvf<F>>>::make(rstd::move(future));
    auto* raw  = rstd::move(task).into_raw().as_raw_ptr();
    schedule(rstd::addressof(raw->base));
}

} // namespace wasmto::futures

extern "C" {

#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
[[clang::export_name("__wasmto_runtime_future_resolve")]]
#endif
void wasmto_future_resolve(rstd::uint32_t state, rstd::uint32_t value) noexcept {
    auto* base =
        reinterpret_cast<wasmto::futures::PromiseState*>(static_cast<rstd::uintptr_t>(state));
    if (base == nullptr || base->completed) return;
    base->resolve(base, rstd::u32(value));
}

#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
[[clang::export_name("__wasmto_runtime_future_reject")]]
#endif
void wasmto_future_reject(rstd::uint32_t state, rstd::uint32_t value) noexcept {
    auto* base =
        reinterpret_cast<wasmto::futures::PromiseState*>(static_cast<rstd::uintptr_t>(state));
    if (base == nullptr || base->completed) return;
    base->reject(base, rstd::u32(value));
}

#if RSTD_ARCH_WASM32 && RSTD_OS_UNKNOWN
[[clang::export_name("__wasmto_runtime_poll_task")]]
#endif
void wasmto_poll_task(rstd::uint32_t task) noexcept {
    auto* state = reinterpret_cast<wasmto::futures::TaskState*>(static_cast<rstd::uintptr_t>(task));
    if (state != nullptr) state->run(state);
}
}
