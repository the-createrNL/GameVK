module;

#include <Common/GameVK.Common.h>
#include <chrono>

export module GameVK.Timer;

namespace GameVK
{
    export class Timer
    {
    private:
        using Clock = std::chrono::steady_clock;
        using TimePoint = Clock::time_point;

        TimePoint start_time;
        TimePoint last_tick;
        u64 total_time; // nanoseconds
        u64 delta_time; // nanoseconds

    public:
        Timer();
        ~Timer();

    public:
        void Tick();

        u64 GetTotalTimeU64() const noexcept; // ns
        u64 GetDeltaTimeU64() const noexcept; // ns

        u32 GetTotalTimeU32() const noexcept; // ms
        u32 GetDeltaTimeU32() const noexcept; // ms

        f32 GetTotalTimeF32() const noexcept; // seconds
        f32 GetDeltaTimeF32() const noexcept; // seconds

        f64 GetTotalTimeF64() const noexcept; // seconds
        f64 GetDeltaTimeF64() const noexcept; // seconds

        u32 GetFPS() const noexcept;
    };
}
