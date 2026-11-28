#pragma once

// Copied from vectrix (github.com/stoatworks-labs/vectrix, MIT, Stoatworks Labs)
// on 2026-09-21, renamed into the astable namespace and otherwise unchanged
// except where a comment below says so. The renderer is the same author's
// energy-conserving beam model; see ATTRIBUTIONS.md and AGENTS.md.
//
// Changed here: the repeat guard (Repeated(), kRepeatSeconds, kMaxRepeats).
// vectrix 0.1.14 has a guard of its own without the stopped-clock limit.
#include <chrono>

namespace astable
{
/**
	The plugin's clock, and the thing that decides how many samples a frame is
	worth.

	Two jobs that both sound trivial and are not.

	**What unit is the host's clock in?** The FFGL header never says. Resolume
	hands over milliseconds -- measured live in Arena 7.27.1 at 20.0 per frame at
	its 50 fps, and the SDK's own Particles sample divides by 1000 -- while the
	offline harness, and any host following the header's silence, sends seconds.
	A plugin that guesses wrong runs 1000x fast or freezes, and no offline
	harness can catch it because the harness is the one sending seconds. So the
	unit is decided from the first plausible frame delta and then stuck to.

	**How long was this frame?** FFGL does not say that either, so it comes from
	the difference between two clock readings -- and that difference has to be
	clamped. An unclamped delta after a dropped frame, a window drag or the
	operator scrubbing the transport asks the engine for half a second of audio
	in one block, which is a 30x energy deposit and a white flash. Clamping is
	one line and it is not optional.
*/
class Clock
{
public:
	/// Advance to this frame. `hostTime` is whatever the host last handed to
	/// SetTime, or a negative number if it never called it.
	void Update( double hostTime );

	/// Declare the host's unit instead of letting Update infer it. The offline
	/// harness renders as fast as the GPU allows, so the calibration -- which
	/// measures host time against real elapsed time -- has nothing to measure.
	void SetScaleForTest( double scale ) { clockScale = scale; }

	/// Seconds since the plugin started, normalised. Monotonic.
	double Now() const
	{
		return now;
	}

	/// The duration of the frame just entered, in seconds, already clamped.
	double FrameSeconds() const
	{
		return frameSeconds;
	}

	/// True when this call is the same instant drawn again. Resolume draws one
	/// instant to the preview, the output and a thumbnail, calling SetTime with
	/// the same time before each; those calls owe the circuit nothing. Before
	/// the guard the clamp below turned every one of them into 1/240 s of
	/// beam, so at three draws a frame the timers ran half as fast again and
	/// the phosphor decayed early. On a repeat nothing here moves: Now(),
	/// FrameSeconds() and the unit vote are as the last real frame left them.
	bool Repeated() const
	{
		return repeated;
	}

	/// How many samples to synthesise for this frame at this rate. Always at
	/// least 2 -- one sample makes no segment and the renderer would draw
	/// nothing -- and never more than kMaxBlock.
	int SamplesForThisFrame( double sampleRate ) const;

	/// True once the host's clock unit has been decided. Logged once, because
	/// it settles an argument about what a host actually sent.
	bool UnitDecided() const
	{
		return clockScale != 0.0;
	}

	/// 1.0 for a seconds host, 0.001 for a milliseconds host, 0.0 undecided.
	double ClockScale() const
	{
		return clockScale;
	}

	/// Drop every accumulated position. Used by the Reset control and whenever
	/// the sample rate changes under us.
	void Reset();

private:
	/// A frame shorter than this is clamped up to it, one longer (a stall, a
	/// scrub or a dropped frame) down to the other. A host clock that has not
	/// moved at all is neither: see Repeated().
	static constexpr double kMinFrameSeconds = 1.0 / 240.0;
	static constexpr double kMaxFrameSeconds = 1.0 / 24.0;

	/// Host time that has moved by less than this (and not backwards) since
	/// the last real frame is the same instant. The fleet's figure.
	static constexpr double kRepeatSeconds = 0.0005;

	/// More repeats than this in a row is not one instant drawn several times
	/// but a clock that has stopped -- a paused transport, a host that never
	/// advances it -- so every call counts again and the circuit keeps running
	/// on the clamp, as it always has for a stopped clock.
	static constexpr int kMaxRepeats = 8;

	std::chrono::steady_clock::time_point startTime = std::chrono::steady_clock::now();

	double clockScale   = 0.0; ///< 0 until decided, then 1.0 or 0.001.
	double lastWallTime = -1.0;
	int secondsVotes    = 0;
	int millisVotes     = 0;
	double lastRawTime  = -1.0;
	double now          = 0.0;
	double lastNow      = -1.0;
	double frameSeconds = 1.0 / 60.0;

	double guardTime = -1.0; ///< The host time of the last call that counted.
	int repeatRun    = 0;    ///< Repeats in a row since then.
	bool repeated    = false;
};

} // namespace astable
