#include "approx.h"

#if defined(__clang__)
	#define APPROXSS_MARKER_ATTR __attribute__((noinline, optnone))
#elif defined(__GNUC__) && (__GNUC__ >= 8)
	#define APPROXSS_MARKER_ATTR __attribute__((noinline, noipa, optimize("O0")))
#else
	#define APPROXSS_MARKER_ATTR __attribute__((noinline, optimize("O0")))
#endif

// Zero-instruction compiler barrier:
// 1. Stops LTO/IPA from proving the stub is pure and dead-code-eliminating calls.
// 2. Stops the compiler from hoisting/sinking buffer accesses across trace-version
//    transitions (add_approx, remove_approx, promote_approx, demote_approx, etc.).
#define APPROXSS_MARKER_BARRIER() asm volatile("" : : : "memory")

uint8_t APPROXSS_MARKER_ATTR ApproxSS::start_level(const int64_t level /*= 0*/) { // 1 parameter
	(void)level;
	APPROXSS_MARKER_BARRIER();
	return 0;
}

uint8_t APPROXSS_MARKER_ATTR ApproxSS::end_level() { // 0 parameters
	APPROXSS_MARKER_BARRIER();
	return 1;
}

uint8_t APPROXSS_MARKER_ATTR ApproxSS::add_approx(
	void * const start_address,
	void const * const end_address,
	const int64_t bufferId,
	const int64_t configurationId,
	const size_t dataSizeInBytes,
	const BufferMode bufferMode /*= BufferMode::Active*/) // 6 parameters
{
	(void)start_address;
	(void)end_address;
	(void)bufferId;
	(void)configurationId;
	(void)dataSizeInBytes;
	(void)bufferMode;
	APPROXSS_MARKER_BARRIER();
	return 2;
}

uint8_t APPROXSS_MARKER_ATTR ApproxSS::remove_approx(
	void * const start_address,
	void const * const end_address,
	const bool giveAwayRecords /*= true*/) // 3 parameters
{
	(void)start_address;
	(void)end_address;
	(void)giveAwayRecords;
	APPROXSS_MARKER_BARRIER();
	return 3;
}

uint8_t APPROXSS_MARKER_ATTR ApproxSS::next_period(
	const bool isLinearIncrement /*= true*/,
	const int64_t orNewSetValue /*= std::numeric_limits<int64_t>::min()*/) // 2 parameters
{
	(void)isLinearIncrement;
	(void)orNewSetValue;
	APPROXSS_MARKER_BARRIER();
	return 4;
}

uint8_t APPROXSS_MARKER_ATTR ApproxSS::enable_global_injection() { // 0 parameters
	APPROXSS_MARKER_BARRIER();
	return 5;
}

uint8_t APPROXSS_MARKER_ATTR ApproxSS::disable_global_injection() { // 0 parameters
	APPROXSS_MARKER_BARRIER();
	return 6;
}

uint8_t APPROXSS_MARKER_ATTR ApproxSS::disable_access_instrumentation() { // 0 parameters
	APPROXSS_MARKER_BARRIER();
	return 7;
}

uint8_t APPROXSS_MARKER_ATTR ApproxSS::enable_access_instrumentation() { // 0 parameters
	APPROXSS_MARKER_BARRIER();
	return 8;
}

uint8_t APPROXSS_MARKER_ATTR ApproxSS::mark_time(const uint64_t elapsedTime /*= 1*/) { // 1 parameter
	(void)elapsedTime;
	APPROXSS_MARKER_BARRIER();
	return 9;
}

uint8_t APPROXSS_MARKER_ATTR ApproxSS::promote_approx(
	void * const start_address,
	void const * const end_address,
	const bool keepPassive /*= false*/) // 3 parameters
{
	(void)start_address;
	(void)end_address;
	(void)keepPassive;
	APPROXSS_MARKER_BARRIER();
	return 10;
}

uint8_t APPROXSS_MARKER_ATTR ApproxSS::demote_approx(
	void * const start_address,
	void const * const end_address) // 2 parameters
{
	(void)start_address;
	(void)end_address;
	APPROXSS_MARKER_BARRIER();
	return 11;
}

#undef APPROXSS_MARKER_BARRIER
#undef APPROXSS_MARKER_ATTR