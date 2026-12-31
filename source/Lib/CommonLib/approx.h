#ifndef APPROX_INSTRUMENTATION_H
#define APPROX_INSTRUMENTATION_H

#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>

#if defined(__clang__)
	#define APPROXSS_MARKER_ATTR __attribute__((noinline, optnone))
#elif defined(__GNUC__) && (__GNUC__ >= 8)
	#define APPROXSS_MARKER_ATTR __attribute__((noinline, noipa, optimize("O0")))
#else
	#define APPROXSS_MARKER_ATTR __attribute__((noinline, optimize("O0")))
#endif

namespace ApproxSS {
	enum class BufferMode : uint8_t {
		Active           = 0,
		Precise          = 1,
		Passive          = 2,
		ActiveAndPassive = 3
	};

	uint8_t APPROXSS_MARKER_ATTR start_level(const int64_t level = 0); // 1 parameter

	uint8_t APPROXSS_MARKER_ATTR end_level(); // 0 parameters

	uint8_t APPROXSS_MARKER_ATTR add_approx(
		void * const start_address,
		void const * const end_address,
		const int64_t bufferId,
		const int64_t configurationId,
		const size_t dataSizeInBytes,
		const BufferMode bufferMode = BufferMode::Active); // 6 parameters

	uint8_t APPROXSS_MARKER_ATTR remove_approx(
		void * const start_address,
		void const * const end_address,
		const bool giveAwayRecords = true); // 3 parameters

	uint8_t APPROXSS_MARKER_ATTR next_period(
		const bool isLinearIncrement = true,
		const int64_t orNewSetValue = std::numeric_limits<int64_t>::min()); // 2 parameters

	uint8_t APPROXSS_MARKER_ATTR enable_global_injection(); // 0 parameters

	uint8_t APPROXSS_MARKER_ATTR disable_global_injection(); // 0 parameters

	uint8_t APPROXSS_MARKER_ATTR disable_access_instrumentation(); // 0 parameters

	uint8_t APPROXSS_MARKER_ATTR enable_access_instrumentation(); // 0 parameters

	// --- Passive injection markers ---

	uint8_t APPROXSS_MARKER_ATTR mark_time(const uint64_t elapsedTime = 1); // 1 parameter

	uint8_t APPROXSS_MARKER_ATTR promote_approx(
		void * const start_address,
		void const * const end_address,
		const bool keepPassive = false); // 3 parameters

	uint8_t APPROXSS_MARKER_ATTR demote_approx(
		void * const start_address,
		void const * const end_address); // 2 parameters
}

#undef APPROXSS_MARKER_ATTR

#endif /* APPROX_INSTRUMENTATION_H */