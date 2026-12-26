# Changelog

## 1.2.27 — 2026-12-26

- **DataMatrix codes packed edge to edge and tilted are now read as a pack.** On 80 synthetic sheets (814 touching codes at different angles, all symbologies, network on, four threads) 1.2.26 read 265 codes at a 100 ms budget and 274 at 500 ms; 1.2.27 reads about 620 and 730, and 810 with no budget. A sheet takes longer (30 → 60 ms at the 100 ms budget), because 1.2.26 stopped after the first code.
- **Small blurred EAN-8.** Digits are now compared with a synthesized barcode when the bars run into each other. On the open Dynamsoft benchmark (network on, no time limit) 98.4 % of EAN-8 codes are read; all our symbologies together — 2513 of 2556 frames and 98.7 % of 3585 codes, with no extra results.
- **New built-in scout network**, trained on more real photos, with a new QR/DataMatrix head and recalibrated empty-frame thresholds. On six open EAN photo sets (6239 frames) the read count is about the same (5046 → 5040 frames, some frames gained, some lost), and the median time on the DEAL set drops from 190 to 63 ms.
- **Fewer wrong barcodes** on crowded, damaged sheets: an uncertain read is checked against a synthesized barcode, and ink spread is taken into account.
- **Less time on fabric and background.** When a 2D detection takes long to read, the library asks a small network whether it is a code at all; a wide box around a single DataMatrix is no longer searched to the end.
- **More QR codes:** overexposed screens, codes on a dark background without a light margin, and a large code shot at close range get an extra pass.
- **Frames with many codes** (network on, no budget): phone photos of a label with a GS1-128 and several EANs 1.79 s → 0.14 s per frame (median, one thread), the same number of codes. Sheets of 20 barcodes: mean 1.40 → 0.93 s in one thread, but 0.30 → 0.33 s in four, because places that were detected but not read get one more look. Mixed synthetic frames with 1–50 codes: same codes, same time.
- **Against 1.2.26 on 9276 photos** (network on, one machine, no time limit): 7838 → 7832 frames read, about 50 frames changed in each direction, none lost on the conveyor and camera sets; the mean time is 432 → 402 ms.
- The C ABI stays at version 1.4.
- Checked with the shipped Linux CLI against the expected outputs of the release test set: all match. The ARM64 package was run on a Raspberry Pi with the network on: no crashes, output identical to the scalar path.

## 1.2.26 — 2026-12-23

- **Faster when looking for all codes.** On the open Dynamsoft benchmark (2556 frames with our symbologies, network on, no time limit, both versions on one machine) the mean frame time drops from 226 to 66 ms in one thread and from 120 to 49 ms in two, with the same 3526 and 3525 of 3585 codes read and no extra results. Doubtful detections next to an already read code now get a short attempt instead of the full time, and barcode fits run only where the image has bars.
- **Looking for one code now reads what looking for all codes reads:** on the same benchmark 2489 → 2512 of 2556 frames give a code.
- **New setting `stopAfterRound`** (`stop_after_round` in C and Python, off by default): finish the frame after the search round that has read at least one code. Faster on multi-code frames, but hard codes on them may stay unread.
- **Against 1.2.25 on our sets at 500 ms** (network on, same machine, one thread): phone photos of a box with many barcodes 1669 → 1731 codes, 14 % faster; public QR photos 748 → 750, 7 % faster; DataMatrix phone photos 163 codes in both, 4 % faster; many-DataMatrix sheets 2273 codes in both; camera conveyor 502 of 503 frames in both, same time. Crowded synthetic canvases with dozens of mixed codes read the same number in one thread and slightly more in two and four; single codes on a few of them changed in either direction.
- The C ABI is now 1.4: the new field took the place of padding, so the size of `unir_settings_t` is unchanged and programs built with an older header keep working.
- The public `Settings.h` in this repository now also declares `emptyFrameCut`, which the library has had since 1.2.22; the headers in the packages were always complete.
- Checked with the shipped Linux CLI against the expected outputs of the release test set: all match. The ARM64 package was run on a Raspberry Pi with the network on: no crashes, output identical to the scalar path.

## 1.2.25 — 2026-12-19

- **More codes read on the open Dynamsoft benchmark** ([Dynamsoft/datasets-from-dynamsoft](https://github.com/Dynamsoft/datasets-from-dynamsoft), synthetic-benchmark, CC BY 4.0) — the 2556 frames that hold only our symbologies, network on, all codes, no time limit, their scoring: 2427 → 2504 frames read in full (95.0 → 98.0 %), 3449 → 3530 of 3585 codes; no extra results, no answer on the 200 empty frames. Code 128 96.4 → 99.8 %, GS1-128 95.3 → 99.3 %, DataMatrix 98.7 → 100 %, QR 99.3 → 99.6 %; perspective frames 84.1 → 97.6 %.
- **What changed:** dmr 1.2.11 inside (skewed and stained DataMatrix, see its changelog); a code read by one engine is passed to the others, so its area is not searched again; short Code 128 and UPC-E read from a crop are confirmed by a second line or by re-synthesis; QR is tried before DataMatrix when the class head says the unread detection is a QR; crops cut short by the frame deadline get the rest of the time only when they look like a code; a QR with perspective gets its third finder from the edges of the other two.
- **Against 1.2.24 on our sets** (network on, same machine): synthetic many-DataMatrix sheets at 60 ms 2157 → 2228 codes, 5 % faster; mixed-code frames in one thread 1728 → 1809 codes, 11 % faster; DataMatrix phone photos from our demo at 500 ms 152 → 169 of 300; public QR photos at 500 ms 767 → 771 codes; camera conveyor (one code, 60–100 ms) 485 → 489 and 490 → 492 frames, pharmacy line 500 → 502, time within ±0.4 %; empty conveyor frames at 500 ms within 2 %. With a frame budget of 3 s or more an empty frame now takes longer (a full-frame DataMatrix search of up to 2 s).
- The C ABI stays at version 1.3.
- Checked with the shipped Linux CLI against the expected outputs of the release test set: all match. The ARM64 package was run on a Raspberry Pi with the network on: no crashes, output identical to the scalar path.

## 1.2.24 — 2026-12-09

- **dmr 1.2.10 inside: more DataMatrix read from crops.** Crops around network detections now try an inverted copy right away when the crop border is dark, a copy with flattened lighting when the border is uneven, and the whole crop as one more candidate; an unread small frame (up to 600 px) is tried once more upscaled ×2. Against 1.2.23, network on, all codes, 500 ms: phone DataMatrix photos from our demo 133 → 142 of 300 frames (142 → 151 codes) in the same time; synthetic many-code sheets 2278 → 2279 codes; pharmacy line (one code, 100 ms) 325 → 326 of 327; camera conveyor 8923 → 8924 of 8959. No code read by 1.2.23 was lost on these sets.
- **Fewer false DataMatrix reads on heavily damaged symbols.** A Reed–Solomon result that uses erasures is rejected when a random word would fit too often. False DataMatrix reads on our stress set: 3 → 0. Synthetic frames: 944 → 945 of 1938 (5 small heavily damaged symbols are no longer read, 6 tilted ones are).
- The C ABI stays at version 1.3.
- Checked with the shipped Linux CLI against the expected outputs of the release test set: all match. The ARM64 package was run on a Raspberry Pi with the network on: no crashes, output identical to the scalar path.

## 1.2.23 — 2026-12-07

- **New built-in scout network.** The trunk was fine-tuned on boxes fitted to the corners of codes actually read by the engines, and the QR/DataMatrix head was retrained with more weight on QR (8-bit integer model, as before). Against 1.2.22 with the network on, all codes, one thread, decode time only (5 rounds, medians): public QR photos (Wikimedia Commons, 128 frames) at 60 / 100 / 500 ms — 91 / 99 / 106 → 98 / 105 / 116 codes; barcode photos (DEAL, every 4th frame) — 545 / 609 / 693 → 563 / 635 / 725; synthetic many-code frames at 60 / 100 ms — 997 / 1412 → 1037 / 1500 (2084 / 2083 at 500 ms); phone DataMatrix shots — 46 / 55 / 63 → 45 / 54 / 63. No new false reads.
- **Barcodes with the network on are no longer lost.** The empty-frame check of 1.2.22 now stops only the 2D engines: the barcode engine still looks at such a frame (about 38 ms on an empty frame). When the network finds no barcode and nothing has been read, the barcode engine also scans the whole frame. If a confident barcode detection is left outside the codes already read, the whole frame is scanned for barcodes even when crops gave other codes. Barcode photos with the network on: DEAL 2870 → 2950 frames (2937 with the network off), SmartEngines 1347 → 1447 of 3000.
- **Barcode crops are wider.** A barcode crop now takes an extra margin of 10 % of the network box side, so the quiet zone and the outer bars are not cut (`Settings::netLinearPad`, CLI `--net-linear-pad`).
- **No useless 2D pass after a barcode.** When a barcode is read but no 2D code, QR and DataMatrix are searched over the whole frame only for a confident (≥ 0.9) and large (shorter side ≥ 64 px) detection. Large barcode photos without a budget: 8.5 Mpx frames 43.8 → 5.3 s per frame, DEAL 13.0 → 8.0 s, EAN product photos 9.3 → 5.2 s; the same codes.
- **dmr 1.2.9 inside: DataMatrix with a shadow at the finder.** With the network on, an unread frame gets one more attempt (up to 600 ms) on a copy with flattened lighting: a shadow of a finger or a box edge at the solid side of the L finder no longer breaks the outline. Unread photos sent to our demo: 9 → 18 of 78 frames; a production line without the network (one DataMatrix, 100 ms) is unchanged.
- The C ABI stays at version 1.3.
- Checked with the shipped Linux CLI against the expected outputs of the release test set: all match; on the registry test images the output is the same as 1.2.22 in every mode (one code type without the network, all codes with and without the network, `--codes 20`). The ARM64 package was run on a Raspberry Pi with the network on: no crashes, output identical to the scalar path.

## 1.2.22 — 2026-12-05

- **Empty frames skip the engines.** The scout network now also tells when a frame has no code at all: little code-like mass in its map, or no detail anywhere in the frame (a flat surface, a lens cap, a dark shot). Such a frame returns "not found" right after the network, without running the QR, DataMatrix and barcode engines. The check costs about 0.3 ms on top of the network and is on by default (`Settings::emptyFrameCut`, CLI `--empty-cut on|off`); it works only when the network runs, so `--net off` behaves as before.
- Empty frames from a production line, all codes, 500 ms budget, 12 threads: mean 362 → 70 ms per frame (×5.2); empty phone photos: 426 → 183 ms (×2.3); other photos without codes: ×1.3–1.5. One code at 100 ms: ×3.4 and ×1.9. On 17 sets with codes (public QR photos, phone DataMatrix shots, synthetic many-code frames, camera sheets, barcodes) no frame lost a code because of the check; in cross-validation on 2882 frames with codes the thresholds lose 2 frames.
- Checked with the shipped Linux CLI against the expected outputs of the release test set: all match. The ARM64 package was run on a Raspberry Pi with the network on: no crashes, output identical to the scalar path.

## 1.2.21 — 2026-12-04

- **Fix: frames without the network are fast again.** In 1.2.20 the DataMatrix engine first tried every full frame downscaled to a side of about 200 px (for large symbols in phone shots), also when the scout network was off — for example with `--sym dm --codes 1`, where the automatic rule turns the network off (a typical production line). On a line with small symbols that attempt never reads anything and cost up to 60 ms per frame. Now the downscaled attempt is used only when the network is on (for its crops and the frame), and without the network the frame is read as in 1.2.19: our camera line set (703 frames, one DataMatrix, network off) — median 70.9 → 7.6 ms per frame, the same codes as 1.2.19; with the network on the output is unchanged.
- **CLI `--serve`:** a request line with `sym=` that selects a specific type with `--codes 1` turned the network off even with `--net on`. Now this happens only with `--net auto`; an explicit `--net on` or `--net FILE` keeps the network for every request.
- Checked with the shipped Linux CLI against the expected outputs of the release test set: all match. The ARM64 package was run on a Raspberry Pi with the network on: no crashes, output identical to the scalar path.

## 1.2.20 — 2026-12-04

- **The scout network tells QR from DataMatrix.** The built-in network now also classifies each detected 2D area as QR or DataMatrix, and the crop is given first to the engine of that kind (the other one still gets the rest of the time). Under a short budget less time goes to the wrong engine. Together with the changes below: public QR photos (Wikimedia Commons, 801 frames) at 60 ms on 12 threads — 546 → 608 codes, BoofCV photos at 100 ms — 537 → 625.
- **Dense frames.** When the network finds more areas than there are crops, 2D codes are searched over the whole frame. A frame that is dense only in 2D codes (few confident barcode detections) is also re-scouted at twice the area, and DataMatrix and QR passes over the whole frame run side by side when the frame budget is 300 ms or more. Synthetic frames with up to 50 codes of four kinds at 60 ms on 12 threads: 2464 → 3823 codes; DataMatrix sheets from a camera: 238 → 2247.
- **A second QR on the frame.** After a crop reads a QR, the frame is scouted again with the read codes masked out, and a QR the network missed the first time is read too.
- **dmr 1.2.8 inside: large DataMatrix symbols.** The frame and the crops are first read downscaled to a side of about 200 px (dmr `Settings::scaleFirstSide`): a symbol with a module of 15–80 px in a phone shot is read in 25–60 ms instead of not at all under a short budget. Phone shots with large DataMatrix codes, 12 threads: 60 / 100 / 500 ms — 6 / 26 / 58 → 34 / 78 / 122 codes. Labels rendered from PDF at 200–300 dpi are no longer cut at rendering seams.
- **QR engine: curved symbols.** For QR versions 7 and up on a curved surface (a bottle, a can), the alignment patterns are located one by one and a thin-plate correction is fitted on top of the homography: UB curved-surface photos at 500 ms — 41 → 74 codes, median frame 500 → 95 ms. A scan cancelled from outside now stops sooner.
- **Barcodes:** the budget is checked inside long steps of the barcode engine (half-size retry, colour conversion), so a short budget is kept on large frames.
- Against 1.2.19 on 10 sets (public QR photos: Wikimedia Commons, BoofCV, zxing-cpp, UB surfaces; phone DataMatrix shots; synthetic many-code and stress frames; camera sheets; DataMatrix validation set), all codes: on 12 threads at 60 / 100 / 500 ms — 10 439 / 11 259 / 13 157 correct codes vs 6 931 / 8 635 / 12 803; on 4 threads — 8 860 / 10 408 / 12 630 vs 6 223 / 6 871 / 12 181. No new false reads.
- Checked with the shipped Linux CLI against the expected outputs of the release test set: all match. The ARM64 package was run on a Raspberry Pi with the network on: no crashes, output identical to the scalar path.

## 1.2.19 — 2026-11-29

- **dmr 1.2.7 inside: more DataMatrix under a short budget on many-code frames.** Crops of the scout network are read in a short round for all codes too, QR detections are no longer tried as DataMatrix crops, and the budget is checked inside long steps. Synthetic frames with 40–50 codes of four kinds (110 frames, 4950 codes), all codes: 4 threads at 100 ms — 52.5 → 74.0 % of the codes, 12 threads at 60 ms — 78.0 → 92.6 %; at 500 ms the median frame 129 → 114 ms (4 threads) and 65 → 59 ms (12 threads). Camera sheets of 20 DataMatrix, 500 ms, 4 threads: median 204 → 183 ms with the same codes.
- **"N codes" stops sooner.** When a fixed number of codes is asked for and the crops have already given it, the full-frame pass is skipped: the same frames with `--codes 10` — mean 102 → 61 ms, p90 183 → 65 ms, the same 1100 codes. Crop windows are scouted once per detection, and the wide window is not read twice.
- **QR engine: harder photos.** A low-contrast pass for frames with a narrow brightness range (synthetic contrast 0.12 / 0.08 / 0.05: 9 / 0 / 0 → 30 / 30 / 21 of 30); finder triples under a strong tilt (synthetic 55–70°: 25 / 12 / 9 / 5 → 28 / 15 / 13 / 6); edge rescue for candidates whose sampling failed outside the data blocks (BoofCV "close" set 0 → 5 of 6); looser perspective for strong triples; alignment nodes on a curved surface kept when they agree with their row or column; inverted near-finder windows for a light code on a dark background. Contour tracing is 9–24 % cheaper, finder patterns are matched by a table of run sums, and hostile inputs (huge declared sizes, truncated and random bytes, degenerate frames) are covered by tests and a fuzzing target.
- **Barcodes: EAN-13 sheets twice as fast.** Segments inside an already read EAN/UPC are no longer fitted as Code 128 in the half-size retry: sheets of 20 EAN-13 — median 269 → 115 ms on one core, 176 → 66 ms on 12, the same answers. The reference tables are built at load (process start 55 → 23 ms).
- **fork() is safe in every engine.** A child process that keeps using a scanner created before `fork()` (gunicorn `--preload`, multiprocessing) no longer hangs: the crop pool, the barcode pool, the QR and DataMatrix pools start their own threads in the child, and the barcode tables no longer initialise lazily during a frame. An exception in a crop task no longer terminates the process: it is passed to the caller.
- Against 1.2.18 on 15 sets (public QR and barcode photos, synthetic stress frames, camera sheets, conveyor), all codes, 60/100/500 ms budgets: on 4 threads 11 654 / 13 962 / 25 502 correct codes vs 11 649 / 12 858 / 25 495, on 12 threads 14 614 / 19 069 / 26 966 vs 13 892 / 18 982 / 26 957.
- Checked against 1.2.18 with the shipped Linux CLI without a budget (all codes, 4 threads): pharmacy conveyor — 4011 codes in both, 886 → 588 s per set; public QR photos (BoofCV, zxing-cpp, UB surfaces) and our demo misses — 1339 → 1361 codes, the new ones match the reference or are second codes on the frame; barcode photos — 142 → 144; 212 negative photos — the same answers; no false codes. The ARM64 package was run on a Raspberry Pi with the network on: no crashes, output identical to the scalar path.

## 1.2.18 — 2026-11-27

- **Barcodes: motion-blurred EAN/UPC.** Rows of an EAN smeared by motion are now read together: a model of the blurred module is fitted over the whole symbol instead of digit by digit. The pass runs in the time left after the regular reading (up to three quarters of the frame budget). Sheets of 20 barcodes from a 5 MP camera (377 frames, barcodes only, network on, 4 s budget): 7242 → 7315 codes (96.1 → 97.0 %), no false reads; EAN-13 sheets 95.0 → 96.5 %.
- **More cores, shorter frames.** The barcode engine shares one thread pool per process instead of starting threads on every pass, searches for candidates in horizontal strips, splits long candidates (a column of labels) into smaller tasks, and the crop engine gets the idle threads of the crop pool. The same sheets on a 14-core Xeon server: median per frame on 12 cores 243 → 150 ms, on 4 cores 262 → 185 ms; CPU time per frame on 12 cores is 1.4× that of one core (was 1.6×). On one core the frame is 5 % slower (389 → 408 ms): the extra codes cost time.
- **Several scanners in one process no longer wait for each other.** With `threads` > 1 the crop pool served one scanner at a time; now, when the pool is busy with another scanner's frame, the task runs in the calling thread. 6 scanners × 2 threads on 12 cores, 100 ms budget: 63 → 84 frames per second with 2 % more codes. For a stream of frames, several scanners with 2 threads each (no more scanners than half the cores) give the best throughput.
- **New setting `Settings::callerFullCore`** (C ABI 1.3 `caller_full_core`, Python `caller_full_core`, CLI `--caller-full-core on|off`), on by default: on Linux the calling thread gets the full core frequency (uclamp) while a frame is read, and its previous value is restored on return. With the schedutil governor the thread that waits for the library threads used to cool down, and the next frame started at a low frequency: sheets on 4 threads — median 187 → 157 ms.
- **Network under a frame budget, priced by its own cost.** When the expected time of the scout network is more than a quarter of what is left of the budget, the frame is read without it; the estimate decays on every skip, so it does not stick.
- **QR engine:** its own thread pool, horizontal strips, a switch of polarity, half-size crops around candidates and a stream of candidates instead of building them all; under a budget the second round shifts the finder window and picks finder triples by geometry. Dense frames (more network detections than crops) are searched for QR and DataMatrix over the whole frame, and again after a 2D code is read in a crop.
- **dmr 1.2.6 inside:** a short budget (60/100/500 ms) on frames from about 900 px is no longer eaten by the reserve for the last attempts.
- Checked against 1.2.17 with the shipped Linux CLI (all codes, 2 threads, 4 s, alternating runs): registry DataMatrix test images 55/55 in both; conveyor SSCC/EAN frames — 257 codes in both, 92–96 s vs 92–98 s per set; QR (401 Wikimedia Commons photos) — 372–374 codes vs 363–373, one more code read in both runs, none lost. The ARM64 package was run on a Raspberry Pi with the network on all test frames: no crashes, output identical to the scalar path.

## 1.2.17 — 2026-11-23

- **Scout network in 8-bit integers.** The built-in network that finds codes on the frame now runs on int8 weights and activations (AVX2, AVX-VNNI, AVX-512 VNNI and NEON kernels, chosen at run time; a scalar reference everywhere else). The model was fine-tuned with quantization in the loop against the float network, so the code boxes keep their size and no codes are lost to tighter crops. The network output is bit-identical between the kernels and to the reference implementation.
- On a production line with a frame budget the network now leaves more time to the engines: with all codes and a 60 ms budget, frames with up to 50 codes give 30 % more codes on all threads and 46 % more on one thread; a conveyor frame is read 11–26 % faster with the same codes.
- **Crop pool: late crops no longer join a finished task**, and the small network layers run without the pool (handing them out cost more than the work).
- The automatic network rule is unchanged: with all symbologies the network runs for any number of codes; with chosen symbologies — only when several codes are wanted and DataMatrix or QR is among them (one code of a known kind is read faster without it).
- **dmr 1.2.4 inside**, unchanged.
- Checked against 1.2.16 with the shipped Linux CLI (all codes, 2 threads, 4 s, alternating runs): registry DataMatrix test images 55/55 in both, 3.2 → 2.3 s per set; pharmacy conveyor (300 frames) — 299 codes in both, 24.1 → 16.3 s; synthetic frames with 1–50 codes (40 frames) — 1055–1056 codes vs 1056, 9.1 → 8.8 s; QR (401 Wikimedia Commons photos) — 366–369 codes vs 363–366, 757 → 719 s (three photos read at 3.87–3.97 s of the budget by 1.2.16 run out of time in 1.2.17, five others go the other way).

## 1.2.16 — 2026-11-22

- **Barcodes: more codes on dense and difficult frames, fewer false reads.** The 1D engine got an overhaul driven by our stress sets (frames with 1–100+ barcodes of all symbologies, blur, skew, low contrast, neighbouring symbols): a check against the nearest rival text for EAN/UPC and Code 128 decisions, skewed candidates and straightened crops beyond the first few, motion-blurred EAN, UPC-E no longer read on half of an EAN-13, GS1-128 with a wrong key check digit not returned, Code 128 read in place of an EAN only where the quadrilaterals match. All codes, 4 s budget, 12 threads, against 1.2.15: barcodes 55.5 → 66.8 %, 58.3 → 66.6 % and 47.6 → 65.5 % on our three stress sets (17 522 and 24 996 barcodes in the larger two); false reads 5 → 2 and 14 → 3 on the first two.
- **Faster barcode reading.** Fewer hypotheses fitted per segment (only symbol lengths consistent with the edges, only near-best hypotheses refined), no re-reading of already read codes in the downscaled retry, one cylinder unwrap axis, vectorized sample normalization. Sheets of labels (2 threads, 64 codes, 4 s): median 613 → 350 ms per frame with 130 more codes; a shelf photo set: 1013 → 488 ms. With barcodes taking less time, more of the budget goes to DataMatrix on mixed frames: 38–40 → 53 % and 44–45 → 56 % of DataMatrix on the stress sets.
- **Frame size limit raised to 200 MP by default** (was 100 MP); `--max-pixels` and the C/Python settings still set it.
- **Nested codes compared by quadrilaterals**, not by bounding boxes: a code inside another code's quadrilateral is the same symbol, a neighbour whose box merely overlaps is kept.
- **dmr 1.2.4 inside**, unchanged.
- Checked against 1.2.15 with the shipped Linux CLI (all codes, 2 threads, 4 s, alternating runs): registry DataMatrix test images 55/55 in both; conveyor SSCC/EAN frames — 256–257 codes vs 250–251, 112 s vs 118 s per set; QR (401 Wikimedia Commons photos) — 369–370 vs 368–370, the same codes. A false-read search over 18 666 public and negative photos found no false codes.

## 1.2.15 — 2026-11-18

- **Codes the network missed on sheets and boxes.** When the read codes of one symbology and size form a grid (a sheet of labels, a box), the empty nodes of the grid — inside it and one ring around it — are read as crops with a short time limit, round after round while a round adds codes; a node with no pattern in it (blank paper) is skipped. A sheet of 20 DataMatrix from a 5 MP camera: 96.2 → 99.9 % of codes; sheets of QR, EAN-13 and SSCC: 96.2 → 98.3 % (all codes, 12 threads).
- **A false detection no longer holds the frame in the all-codes mode.** Every crop first gets a short limit (80 ms); a real code is read in 5–60 ms, a false one used to take the full limit in the tight and then the wide window (~750 ms). Barcode crops still get the full limit at once (in 80 ms ssccr read only one or two codes of a window holding several). Crops not read in the short round get the full limit when they look like the read codes, or all of them when the read codes differ in size and a 2D code is among them. The DataMatrix sheet: median 986 → 388 ms; a 20 MP box with 10 DataMatrix on 2 threads: 2508 → 1294 ms, 12 threads: 1686 → 772 ms.
- **Dense frames: similar-size measure from codes read before the crops.** On a dense frame barcodes are read over the whole frame first, and the crops (2D only) could read nothing — the "looks like the read codes" measure stayed empty, small false DataMatrix detections got the full round and started a whole-frame DataMatrix/QR search (about 3 s). Now the measure comes from the codes already read.
- **CLI: `--batch` and `--folder` print an image's lines right after reading it** (they used to be buffered until the end of the run).
- **dmr 1.2.4 inside**, unchanged.
- Checked against 1.2.14 with the shipped CLI (all codes, 2 threads, 4 s): registry DataMatrix test images 55/55 in both; conveyor SSCC/EAN frames — 247–249 codes vs 241–251 (two alternating runs each), 0.8–0.9 s vs 0.9–1.0 s per frame; QR (401 Wikimedia Commons photos) — 352 vs 344.

## 1.2.14 — 2026-11-17

- **Faster scout network, the same output.** Tensors are no longer zero-filled and reallocated on every frame (they live between frames, in buffers shared by lifetime — 26 MB at a 1 MP input); the upsampling is fused with the addition; SiLU runs right after each convolution strip; the frame is downsized with AVX2 kernels; wide 3×3 convolutions run directly, without im2col. The network output is bit-identical to 1.2.13. A box with 10 DataMatrix, frame from memory, 12 threads: 20 MP — median 81 → 72 ms, 40 MP — 114 → 78 ms.
- **Wide retry right away on frames of same-size codes.** In the all-codes mode a crop not read in the tight window waited for the wide window until all tight crops were done, and each false detection took the whole crop limit (350 ms). On 2 threads that used up the crop share of the budget, and codes with a large module (cut by the tight window, read by the wide one in 5–35 ms) were lost. Now the wide retry follows at once when the read codes are of one size and few similar detections are still waiting. 20 MP box, 2 threads, all codes: 785 of 810 codes instead of 739.
- **A square "barcode" detection is also read as DataMatrix.** The network sometimes takes a DataMatrix for a barcode (confidence 0.998); a confident barcode detection with nearly square sides now also gets a DataMatrix attempt in a 2D window. A 9 MP camera with 24 DataMatrix per frame: 99.8 % of codes instead of 98.1 %, the same time; our stress set of mixed codes: 6988 codes instead of 6908–6915.
- **`ScanResult::timedOut` only by the frame deadline.** The own limit of a crop (250 ms) set it too, and the utility printed "budget: exhausted" without `--budget-ms`. Now the flag means the budget or the safety timeout ran out; the utility names which one, and says so when the budget ran out while the image file was still being read (it used to say the image could not be decoded).
- **License server refusal explained**: the code `CLIENT_OUTDATED` (a request without a nonce) — an outdated program or a request altered on the way.
- **dmr 1.2.4 inside.**
- Checked against 1.2.13 on the sets of the previous checks (DataMatrix test set, SSCC conveyor photos, QR photos from Wikimedia Commons), 2 threads, 4 s budget, all codes: the same codes; one QR photo is read at 3.87 s of the 4 s budget by both versions and now and then misses it.

## 1.2.13 — 2026-11-17

- **Cancelled crops are dropped by every engine.** When the given number of codes is read, the crops of false detections still running are cancelled. dmr dropped such a crop, but then the QR engine went on with it, and the short round still started the wide retry. A box with 10 DataMatrix, 20 MP, all symbologies, frame from memory, 12 threads: crops ran 43 ms past the last code (p90 61), now 5 (p90 15); median 129 → 96 ms, p90 365 → 271 ms; 40 MP — 190 → 155 ms. With DataMatrix only — as in 1.2.12.
- The barcode mask is built once per frame pass instead of once per masked engine; the QR finder check of a crop window is not repeated. Same results.
- **dmr 1.2.3 inside.**
- Checked against 1.2.12 on the sets of the previous checks (DataMatrix test set, SSCC conveyor photos, QR photos from Wikimedia Commons), 2 threads, 4 s budget, one code and all codes: the same codes; the few differences come from the time limit — 1.2.12 loses the same photos on a repeated run.

## 1.2.12 — 2026-11-17

Industrial camera frames of 20–40 megapixels: the scout network sees all codes on them, also on very dark and overexposed frames, and the frame is read several times faster.

- **Network on large and dark frames.** On frames larger than 8 MP the network looks at a 1 MP input instead of 250 thousand pixels; dark and low-contrast frames are stretched in brightness before the network.
- **Short round of crops with cancellation.** When the number of codes is given (`maxCodes` > 0), crops are first read with a short time limit (25 ms tight, 80 ms wide); as soon as that many codes are read, the remaining crops are cancelled; crops left unread get the full limit in the second round (a crop smaller than the read ones — with the wide window).
- **Dense large frames.** On frames larger than 8 MP with many detections, barcodes left unread by the full-frame pass are finished from crops; a large barcode box gets half its side as margin instead of one and a half.
- 12 threads, frame from memory, 10 DataMatrix per frame: 20 MP camera frames — 785 of 810 codes instead of 611, median 84 ms instead of 438; 40 MP — 200 of 200 instead of 156, 115 ms instead of 618; overexposed 20 MP — 200 of 200 instead of 142. Synthetic frames with up to 50 mixed codes: dark — 99.7 % of codes instead of 96.7 %; 24–48 MP dark — 98.7 % instead of 91.0 %, EAN-13 there 97.3 % instead of 87.7 %.
- **dmr 1.2.2 inside.**
- Checked against 1.2.11 on the sets of the previous checks (DataMatrix test set, SSCC conveyor photos, QR photos from Wikimedia Commons), 2 threads, 4 s budget, all codes: the same photos and codes read.

## 1.2.11 — 2026-11-15

- **Tighter DataMatrix crops.** A DataMatrix found by the network is read first from a crop with a 5 % margin (it was 30 %), and only if that fails, again with 30 %. The wide crop took in the label edge and the background, and the DataMatrix engine fell into a deep search that did not fit the crop's 250 ms. QR detections — and DataMatrix detections whose wide crop shows QR finder patterns — are read with the wide crop at once: a QR needs its quiet zone.
- DataMatrix, 2 threads, 4 s budget, all codes: 12-megapixel frames with 16 symbols — 95.5 % of codes instead of 86.9 %; crops of real photos with one symbol — 100 % instead of 90 %, 33 ms instead of 235; with 8 symbols — 95.2 % instead of 82.5 %; with 16 — 88.2 % instead of 79.0 %. QR and linear barcodes: the same codes read.
- **dmr 1.2.1 inside.**
- Checked against 1.2.10 on the sets of the previous checks (DataMatrix test set, SSCC conveyor photos, QR photos from Wikimedia Commons), one code and all codes: the same photos and codes read. On the QR photos with all codes the median frame time grew from 0.71 to 0.99 s (mean +3 %): DataMatrix-like detections on photos are now read twice.

## 1.2.10 — 2026-11-15

- **All available threads by default.** `Settings::threads` (C ABI `threads`, Python `threads`, CLI `--threads`) now defaults to 0 — all threads available to the process, where available is the smallest of the core count, the CPU affinity mask and the container's CPU quota (cgroup), so in a container the library does not start threads for every host core. The threads are used by the engines reading the frame (DataMatrix, QR, linear), by the scout network and by its crops; an embedder with its own frame pool sets 1. Before, the default was 1.
- **dmr 1.2.0 inside**, with its own network switched off (unir has its own), and the same thread limit as unir.
- **Faster network, on several threads.** The scout network output is split across threads; the frame is converted to gray and downscaled row by row without a full-size float copy. Same detections, bit for bit.
- **Fixed:** in multi-code mode with `threads` above 1 the crops could return more codes than requested (`multi(2)` gave 3); this was also the case in 1.2.9 when `threads` was set above 1.
- Checked against 1.2.9 with a 4 s budget and 2 threads, as in our demo, all codes: with the network the answers are the same frame by frame (DataMatrix test set 55 of 55; SSCC conveyor photos 139 of 139, 251 codes; QR photos from Wikimedia Commons 68 with 93 codes); with `--net off` the same, one more QR photo read. Without `--threads`, on two cores, unir takes exactly two threads.

## 1.2.9 — 2026-11-15

- **Scout network built in and on by itself.** The network model is now inside the library (no separate file). `Settings::netMode` (C ABI `use_net`, Python `use_net`, CLI `--net auto|on|off`): **Auto** (default) — with no symbologies chosen, the network for any number of codes; with symbologies chosen, for several codes when DataMatrix or QR is among them (barcodes, and a single code of a known kind, are as well read and faster without it); **On** — always; **Off** — never. `netModel` (your own `.unet` file) keeps working and turns the network on, as before.
- **Many codes in a frame read much better on one thread.** With more than 8 network detections and one thread, the crops used to be skipped and the whole frame searched; now the crops are read at any count. Crops of real photos, 9–50 codes per image, all codes, 4 s budget, one thread: 63–79 % → 85–92 % of codes read (DataMatrix 11 % → 70 %), and faster. Stress set of 1,000 synthetic frames with 3–300 codes: about as many codes as without the network (−1 %), 1.4 times faster.
- **Known kind and number of codes** (real photo crops, share of images with all N codes read, without → with the network): DataMatrix, 5 codes 14 % → 52 %, 10 codes 0 % → 36 %; QR, 5 codes 46 % → 98 %, 10 codes 30 % → 88 %, and 2–4 times faster.
- **No false barcode from half a symbol.** A network detection covering half of an EAN-13 could make the linear engine read a different, checksum-valid number. A barcode whose box lies almost entirely inside a larger barcode already read is now dropped.
- **AVX2 network kernels** written by hand: the network output is 2.6–3.6 times faster on AVX2 processors, with the same detections.
- **Second barcode of a label with several threads.** With the network on and `threads` above 1, a crop returned at most one code, so when one detection covered two barcodes (an SSCC and an EAN on the same label) the second one was lost. Now a crop returns as many codes as requested, as with one thread, and the answer does not depend on the number of threads: on 139 conveyor photos with SSCC, 2 threads, all codes, 144 → 251 codes.
- C ABI 1.2: the `use_net` field at the end of `unir_settings_t`; callers built with older headers get Auto.
- Checked against 1.2.8 with a 4 s budget and 2 threads, as in our demo, all codes. With `--net off` the answers are those of 1.2.8 (one SSCC photo read at the very end of the budget differs). With the default Auto: DataMatrix test set 55 of 55; SSCC conveyor photos 139 of 139, 251 of 252 codes; QR photos from Wikimedia Commons — 68 instead of 64 photos with a code, but 93 instead of 94 codes: after a QR is read in a crop, the full QR search over the frame is skipped, and a small QR missed by the network next to it is lost (the frame is read in 0.1–0.5 s instead of 4 s). Set `netMode` to `Off` if you need every QR of a photo with many of them.

## 1.2.8 — 2026-11-14

Vector kernels for AVX-512 and ARM (NEON) in all engines; the answers are the same as in 1.2.7.

- **Scout network much faster on AVX-512.** On processors with AVX-512 (Intel Xeon since Skylake-SP, Ice Lake, Sapphire Rapids; AMD Zen 4 and Zen 5) the scout network (`netModel`) runs its convolutions with 512-bit kernels: on an AMD Ryzen 9 9950X3D, one core, the network output is 3.8 times faster than with AVX2, with the same detections. On 64-bit ARM it uses NEON kernels.
- **Engines.** DataMatrix (dmr 1.1.3): AVX-512 kernels for warping, line segment detection, thresholds and grids, −6.5 % per frame against AVX2 on Zen 5; three more NEON kernels on ARM. Code 128 / GS1-128 / EAN: NEON kernels — −37 % per frame on a Raspberry Pi 4; AVX-512 kernels, −0.9 % on Zen 5. QR: NEON kernels (−7 % on a Raspberry Pi 4) and AVX-512 kernels.
- No clock drop under AVX-512 on Zen 5 (5.45 vs 5.50 GHz on one core, 5.34 vs 5.39 GHz on all 16). `UNIR_SIMD=avx2` (and `DM_SIMD`, `SSCCR_SIMD`, `QRR_SIMD` for the engines) forces the AVX2 kernels.
- Checked against 1.2.7 with a 4 s budget, as in our demo: DataMatrix test set 55 of 55, SSCC conveyor photos 139 of 139, QR photos from Wikimedia Commons — the same strings.

## 1.2.7 — 2026-11-12

- **More codes within a short time limit.** With a per-frame limit of up to one second (`budgetMs`, or what remains of `timeoutMs`) and one code requested, the linear-barcode engine first reads a large image downscaled by 3 and then by 2, and only then the full image: on 8–12 megapixel photos the full pass took hundreds of milliseconds and often did not read a large sharp symbol at all (texture on the plateaus of wide bars), while the downscaled one reads it in 5–30 ms. The barcode detector and the cylinder unwarping now also check the limit, so it is exceeded by at most ~20 ms. On 450 photos with barcodes from public sets (one core): within 60 ms 362 → 396, within 100 ms 389 → 421; on 139 real conveyor frames with SSCC the same 130 within 60 and 100 ms as before.
- Without a time limit (or with a limit over one second) the answers are byte-for-byte those of 1.2.6.

## 1.2.6 — 2026-11-12

- **No false reads of EAN/UPC and Code 128 on our photo sets.** We searched for false reads on 18,586 images: our 1D photo sets, the whole SmartEngines set (including 6,336 Code 39, Codabar and Code 93 images, where any read of ours is false), 4,231 images without a barcode and conveyor frames. In color, 1.2.5 returned 14 false codes there; in grayscale, 8. Now none, and none on the same images shifted by half a pixel, scaled by 0.9, with noise or JPEG 85. The causes were a piece of a longer symbol (or of a neighbouring one) read as a short code, because the quiet zone beyond the end of the scan line or the crop was treated as empty; and a long Code 128 decoded on the bars of another symbology. Quiet zones are now checked on the frame itself beyond the line and the crop, and a Code 128 must match the expected number of bars and spaces.
- **More codes on color photos.** When nothing is read on a color frame and a symbol is seen, the frame is read once more from its blue channel: colored bars or labels that lose contrast in the grayscale conversion keep it there. Nearly gray frames skip this pass. On the same images, 111 more codes read in color (5,472 → 5,583), with no false reads.
- SSCC reading is byte-for-byte the same (5,840 synthetic frames and the tilt grid).
- Frames where nothing is read take longer in color (about +28 % on average, within the same time budget); about +8 % on average over all frames.

## 1.2.5 — 2026-11-11

- **Faster on phone photos.** The DataMatrix engine is updated to dmr 1.1.2: a large candidate is downscaled already in the full pass (to 640 pixels instead of 2048), and the extra detectors for strongly tilted symbols run only on frames whose shorter side is under 1000 pixels — on a phone photo they took up to 2.8 s of a 4 s budget and read nothing.
- **QR codes taken for a barcode.** With the scout network on, a QR code that the network confidently took for a linear barcode was tried only by the linear engine and was lost. Now, if the linear engine reads nothing on such a find and the QR finder patterns are seen in it, the QR engine is tried too.
- On 609 unread photos from our online demo and chat bot (scout network on, 2 cores and a 4 s budget, as in our demo; two runs): 186 and 184 → 190 and 191 photos read with one code, median time 3770 → 3570 ms; 189 → 189 and 191 with all codes (the few photos that change either way are read at the very end of the budget). On our set of 130 photos with QR codes, all codes: 126 → 127. Camera, conveyor and EAN sets: the same frames read.

## 1.2.4 — 2026-11-10

- **No wrong SSCC numbers on heavy motion blur.** With motion blur of about 7 pixels across the bars (about three modules at 2.2 pixels per module) the reader could return a wrong SSCC: both the Code 128 checksum and the SSCC check digit matched and two scan lines of the same symbol agreed, but in one position two characters scored almost the same and the wrong one won. An SSCC line is now accepted only if it is confident overall or the best character beats the second best in every position by a margin. On 7840 synthetic SSCC frames: wrong reads 2 → 0, read 6211 → 6185 (all losses at 7 px motion blur); on real conveyor frames the results are the same. EAN/UPC and other Code 128 are not affected.

## 1.2.3 — 2026-11-10

- **Large DataMatrix on phone photos.** The DataMatrix engine is updated to dmr 1.1.1: a symbol that fills a big part of a photo (500–1800 pixels across, 15–80 pixels per module) was found but not read, because the sampling grid caught on the print texture inside the modules. When nothing is read, each large candidate is now retried cut out and downscaled to about 240 pixels across, and the whole frame is retried downscaled by 4, 6 and 8 for symbols the detectors see only in pieces (dot-peen marking, laser on metal). With short budgets (60–100 ms) the retries are skipped.
- On 609 unread photos from our online demo and chat bot (scout network on, 4 s budget): 174 → 198 photos read with one code, 172 → 198 with all codes; no frame lost, no string changed.
- Frames where nothing is read spend more time, within the same budget.

## 1.2.2 — 2026-11-09

- **Tilted labels are read.** A label tilted away from the camera around a slanted axis turns the barcode into a parallelogram: its bars are no longer perpendicular to the symbol axis, so a scan line across the bars left them before reaching the stop pattern. The reader now estimates this skew and reads such symbols along their axis. On our synthetic SSCC set with a label tilted by 55° and 65°: 50 of 50 frames each (21 and 15 before).
- **More linear codes on real photos.** EAN/UPC and Code 128 in a skewed region are read from a straightened crop. On public photo sets: DEAL 2843 → 2876 of 3200, SmartEngines 1273 → 1391 of 3000, Open Food Facts 134 → 137 of 145. No false reads on 4231 photos without a barcode.
- Frames where nothing is read take longer: about 92 → 142 ms on average with all symbologies enabled, within the same time budget.

## 1.2.1 — 2026-11-06

- **The time budget is kept on large photos.** On 12-megapixel photos with a textured background the 1D barcode detector merged thousands of small regions pair by pair before its first budget check, so with `budgetMs` = 60 a frame could take up to 0.7 s (once 2 s). The merge now looks up neighbours by position and bar angle; the budget is overrun by at most ~30 ms. Results are byte-for-byte the same as in 1.2.0.

## 1.2.0 — 2026-11-06

Licensing for containers; reading is the same as in 1.1.0.

- **Containers: instance license.** In Docker and Kubernetes the library now runs under an *instance* license: each running process takes a seat on the license server at start, reports in the background every 30 minutes and frees the seat on a normal exit; containers can be recreated freely. Pass the key in the `UNIR_LICENSE_KEY` environment variable or as the `/run/secrets/unir.key` secret (checked in that order, then the key file next to the library). What counts is how many instances run at the same time; peaks up to twice the purchased number are allowed within a monthly allowance. Without a connection to the license server an instance keeps working for 7 days since its last report.
- **No trial without a key in a container.** Container state disappears on every restart, so a local trial would restart forever; instead get a container trial key (2 instances, 30 days) in your account. Outside containers the 30-day trial works as before. A machine license key is not activated in a container — the message says an instance license is needed.
- **Worker processes after fork** (gunicorn with `--preload`, `multiprocessing`, uWSGI without `lazy-apps`) are separate instances: each worker takes its own seat on its first scan, and a master process that does not scan itself frees its seat within 30 minutes.
- **Emergency extension.** If our license server is unavailable for a long time, the offline period can be extended by a signed notice published on independent mirrors (up to 30 days); the library fetches it by itself. `LicenseStatus::emergencyUntil` (`emergency_until` in Python and in `--license status --json`) shows the extended deadline.
- **Offline machines for the whole term.** A machine without internet can be activated with a file for the whole paid subscription term: tick "Machine without internet — work the whole term offline" when uploading the activation request in your account.
- Details: [license in Docker and Kubernetes](https://libscanner.com/en/articles/library-license-docker-kubernetes/).

## 1.1.0 — 2026-11-05

- **QR codes**: QR model 2, versions 1–40, including GS1 QR (`Symbology::Qr`, `UNIR_SYM_QR`, `qr` in `--sym`). Text is UTF-8 (ECI, kanji from Shift-JIS); an FNC1 inside GS1 QR is the Gs separator (0x1D), as with DataMatrix.
- **Scout network** (optional, shipped in the package as `share/unir/net/seg16a.unet`; in the wheel — `unir.default_net_model()`): finds the codes first (class and region, 15–25 ms), the reader then decodes the crops. `Settings::netModel`, `netConf`, `netFallback`, `threads`; `Scanner::netReady()` / `netError()`; `--net` in the command-line tool.
- **C ABI 1.1**: `net_model`, `net_conf`, `net_fallback`, `threads` appended to `unir_settings_t` (callers built with the 1.0 header work as before), `unir_scanner_net_ready()`, `unir_scanner_net_error()`.

## 1.0.1 — 2026-11-02

First release on GitHub and PyPI.

- Messages in English: the command-line tool, license messages and library errors speak English on any non-Russian system and Russian on a Russian one. `--lang ru|en` or the `LIBSCANNER_LANG` environment variable set the language explicitly; the language of `status().message` and library errors follows the same variable. `--json` output and `--batch`/`--serve` result lines do not depend on the language.
- DataMatrix engine updated to dmr 1.0.13 (non-ASCII file paths on Windows and POSIX).

## 1.0.0 — 2026-10-25

First release.

- C++20 static library `libunir.a` (headers `include/unir/`), flat C ABI library `unir_c` (`unir/unir_c.h`).
- Python package `unir` (wheels for Windows x64 and Linux x86-64, ARM64, ARMv7; Python 3.9+), with the `unir` command.
- Command-line tool `unir`: single image, `--batch`, `--folder`, `--serve`, `--license`.
- Symbologies: DataMatrix (ECC 200), Code 128, GS1-128 (SSCC), EAN-13, EAN-8, UPC-A, UPC-E; one time budget per frame for all of them.
- Platforms: Windows x64, Linux x86-64, Linux ARM64, Linux ARMv7 (Raspberry Pi).
- 30-day trial from the first run on a machine; license activation online or offline.
