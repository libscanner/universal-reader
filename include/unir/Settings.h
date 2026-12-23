#pragma once

#include <string>

#include "Image.h"
#include "Symbology.h"

namespace unir {

struct Settings {
    /// A frame stream from one camera: the DataMatrix engine keeps a symbol
    /// size hint between frames. This is how the dmr and unir tools work.
    static Settings stream();
    /// Frames are unrelated; DataMatrix tries all standard sizes if the size
    /// could not be measured.
    static Settings single();
    /// Up to maxCodes codes per frame (0 — all).
    static Settings multi(int maxCodes = 0);

    /// Which symbologies to look for.
    Symbologies symbologies = kAllSymbologies;

    /// 1 — stop at the first code read (any symbology), N — up to N, 0 — all.
    int maxCodes = 1;

    /// Finish the frame after the search round that has read at least one code
    /// (with several codes requested; changes nothing when maxCodes = 1). The
    /// round is completed, so this is not "one code": usually all codes of the
    /// frame are read, but not the hard ones — they need the next rounds.
    /// false — all rounds. Since unir 1.2.26.
    bool stopAfterRound = false;

    /// Time limit per frame, ms — ONE for all symbologies: the engines share
    /// it in turn. 0 — no limit (timeoutMs applies).
    double budgetMs = 0.0;

    /// Safety cut-off, ms: the same interruption as budgetMs, but it does not
    /// change how the engines work. 0 — the 60 s ceiling.
    double timeoutMs = 10000.0;

    ImageLimits imageLimits{};

    /// DataMatrix mode: stream (size hint between frames) or single frames.
    enum class Mode { Stream, Single, Multi };
    Mode mode = Mode::Stream;

    /// Scout network. With it, it first finds the codes (class and region,
    /// 15–25 ms), the engines read the crops, and the full search follows
    /// netFallback; without it, the engines go in their own order over the
    /// whole frame. The model is built into the library (seg16n); netModel —
    /// your own model from a file. Auto (default, unir 1.2.9) — by the task,
    /// see netEnabled(): no symbologies chosen (all are searched) — the
    /// network for any number of codes; chosen — only for several codes
    /// (maxCodes ≠ 1) and if DataMatrix or QR is among them. Barcodes and a
    /// single code of a known kind are faster without the network at the same
    /// reading; two-dimensional codes gain a lot from it. On — always, Off —
    /// no network.
    enum class NetMode { Auto, On, Off };
    NetMode netMode = NetMode::Auto;
    /// Your own network model (.unet) instead of the built-in one; empty — the
    /// built-in one. A path given with Auto always turns the network on (as
    /// before unir 1.2.9).
    std::string netModel;
    /// Network confidence below which a detection is ignored.
    float netConf = 0.35f;
    /// Extra margin of a barcode crop beyond the usual one, as a share of the
    /// network box side: the boxes of the network follow the bars, and without
    /// the margin the quiet zone and the outer bars may be cut. 0 — the margin
    /// of unir 1.2.22 and earlier.
    float netLinearPad = 0.10f;
    /// Full search after the crops. Always — always (the crops only speed up
    /// the first read); Unread — only for classes the network found but did not
    /// read, and for a frame where it found nothing: symbologies the network
    /// does not see are not searched at all. QR and DataMatrix over the whole
    /// frame — only if the crops read no two-dimensional code; if a barcode was
    /// read, only for a confident (≥ 0.9) and large (shorter side ≥ 64 px)
    /// two-dimensional detection. In single-code
    /// mode — always, if the crops gave nothing.
    enum class NetFallback { Always, Unread };
    NetFallback netFallback = NetFallback::Unread;
    /// Empty frame — no engines (when the network ran): nothing on the network
    /// map looks like a code, or the frame is flat (black, covered lens, even
    /// background) — NotFound at once. Trades a rare hard frame for time.
    /// false — the engines run on every frame. Since unir 1.2.22.
    bool emptyFrameCut = true;
    /// How many threads one frame may use, including the caller: 0 — all
    /// threads available to the process (default), N — at most N, 1 — only
    /// the caller (for an embedder with its own frame pool).
    ///
    /// Available means the smallest of the machine's core count, the process's
    /// CPU affinity mask and the container's CPU quota. The threads are used
    /// by the engines reading the frame (dmr, qrr, ssccr), by the network and
    /// by the reading of its crops in multi-code mode.
    ///
    /// This is a limit on participation, not the number of threads in the
    /// process: the library's thread pools are per process, are started with
    /// the first scanner or frame and are never destroyed. So even with
    /// threads = 1 the process has pool threads: they take no work of the
    /// frame and sleep (no CPU time), but their stacks take memory.
    ///
    /// What is read does not depend on the number of threads, except for
    /// frames that hit the time limit (a crop has its own limit, 250 ms).
    int threads = 0;
    /// Full core frequency for the calling thread during scan()/scanFile()
    /// (Linux, uclamp util_min = 1024; the previous value is restored on
    /// return). With the schedutil governor a thread that waits for the
    /// library's threads cools down, and the next frame runs at a low
    /// frequency: sheets of 20 barcodes on 4 threads — median 187 -> 157 ms,
    /// a conveyor frame — 67.7 -> 64.5 ms on average. false — leave the
    /// caller's thread alone (it has its own scheduling policy). Without
    /// uclamp in the kernel, or when it is not permitted, nothing happens.
    /// The library's own pool threads always set the hint.
    bool callerFullCore = true;
};

/// Whether the scout network is on with these settings (Settings::netMode).
inline bool netEnabled(const Settings& s) {
    if (s.netMode != Settings::NetMode::Auto) return s.netMode == Settings::NetMode::On;
    if (!s.netModel.empty()) return true;
    if ((s.symbologies & kAllSymbologies) == kAllSymbologies) return true;   // kind of code not given
    return s.maxCodes != 1 && (has(s.symbologies, Symbology::DataMatrix) || has(s.symbologies, Symbology::Qr));
}

} // namespace unir
