module;

#include <Common/GameVK.Common.h>
#include <chrono>

module GameVK.Timer;

namespace GameVK
{
    namespace
    {
        constexpr f32 kNsToSecF32 = 1.0f / 1'000'000'000.0f;
        constexpr f64 kNsToSecF64 = 1.0 / 1'000'000'000.0;
    }

    Timer::Timer()
        : start_time(Clock::now())
        , last_tick(start_time)
        , total_time(0)
        , delta_time(0)
    {}

    Timer::~Timer() = default;

    void Timer::Tick()
    {
        const TimePoint now = Clock::now();

        delta_time = static_cast<u64>(
            std::chrono::duration_cast<std::chrono::nanoseconds>(now - last_tick).count());

        total_time = static_cast<u64>(
            std::chrono::duration_cast<std::chrono::nanoseconds>(now - start_time).count());

        last_tick = now;
    }

    u64 Timer::GetTotalTimeU64() const noexcept { return total_time; }
    u64 Timer::GetDeltaTimeU64() const noexcept { return delta_time; }

    u32 Timer::GetTotalTimeU32() const noexcept
    {
        return static_cast<u32>(total_time / 1'000'000ull); // ns -> ms
    }

    u32 Timer::GetDeltaTimeU32() const noexcept
    {
        return static_cast<u32>(delta_time / 1'000'000ull); // ns -> ms
    }

    f32 Timer::GetTotalTimeF32() const noexcept
    {
        return static_cast<f32>(total_time) * kNsToSecF32;
    }

    f32 Timer::GetDeltaTimeF32() const noexcept
    {
        return static_cast<f32>(delta_time) * kNsToSecF32;
    }

    f64 Timer::GetTotalTimeF64() const noexcept
    {
        return static_cast<f64>(total_time) * kNsToSecF64;
    }

    f64 Timer::GetDeltaTimeF64() const noexcept
    {
        return static_cast<f64>(delta_time) * kNsToSecF64;
    }

    u32 Timer::GetFPS() const noexcept
    {
        const f32 dt = GetDeltaTimeF32();   // seconds
        if (dt <= 0.0f) return 0;            // first frame guard
        return static_cast<u32>(1.0f / dt);
    }
}