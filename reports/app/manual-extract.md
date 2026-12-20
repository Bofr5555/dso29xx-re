# DSO-29xx manual extract (static documentation analysis)

Scope: everything a sigrok driver / firmware re-implementer can learn from the vendor documentation alone.
No vendor code was executed. Sources:

| Tag | File | Notes |
|---|---|---|
| **[B]** | `docs/text/users_manual_dso29xxb.txt` | "User's Manual DSO-29xx 5 in 1 ... Revision IV, Software Win98/me/2000/xp Version". 1535 lines. Printed page numbers 1–46 appear on their own line (the *text* has 46 pages; the "92 pages" in the task is probably the PDF page count incl. figures). Citations: `B:L<line> p<page>`. |
| **[AB]** | `docs/text/users_manual_dso-29xxa_b.txt` | "DSO-29xxA&B Series User's Manual Revision I". 1791 lines, pages 1–74. Citations: `AB:L<line> p<page>`. |
| **[PL]** | `docs/text/DSO29xxAB.txt` | Polish quick-start / spec sheet for A&B series (distributor). 183 lines. |
| **[BR]** | `docs/text/dso-29xx.txt` | English brochure / data sheet: DSO-2902, DSO-2904, DSO-25216A. 199 lines. |
| **[ARC]** | `docs/text/archiwum_readme.txt` | CD readme (older CD). 48 lines. |
| **[RM]** | `docs/text/readme.txt` | CD readme (newer CD). 34 lines. |
| **[BH]** | `input/dso29xxb/dso29xx_cab/manual.htm` | RoboHELP HTML help shipped with `dso29xx.exe` (file date 2005-12-22). Stripped with an `html.parser` script; citations `BH:§<section>` plus line `~L<n>` in the stripped text (scratch copy, regenerate with the same method if needed). |
| **[ABH]** | `input/dso29xxa_b/dso79xx_cab/manual.htm` | HTML help shipped with `dso79xx.exe` (file date 2009-05-04, charset big5, FrontPage 6). Same citation style `ABH:§<section> ~L<n>`. |
| (x-ref) | `docs/text/dso29xxdll.txt` | **Not in the assigned reading list**; only skimmed (L1–200) to cross-check enums mentioned in the manuals. Marked **[DLL]** where used. It deserves its own full extraction. |

Legend: **CONFIRMED** = stated in a document (quoted / cited). **INFERRED** = my deduction, not stated.

---

## 0. Executive summary (most driver-relevant facts)

1. Two hardware generations exist:
   - **DSO-29xx "B-software" series** (DSO-2902 / DSO-2904, memory variants 64K/128K/256K/512K/1M): **parallel port (EPP or BPP, EPP preferred)**, USB only through a separate "USB 2.0 Adapter" box; 12 V supply; 8-bit ADC; 250 MSa/s all-channel, 500 MSa/s in 1-channel (2902) / 2-channel (2904) mode for 512K/1M units; 8 (2902) or 16 (2904) logic channels; one trigger word 0/1/X; threshold −1…+3 V by 50 mV; trigger delay 16M (32M in 1-ch mode). Program `dso29xx.exe`.
   - **DSO-29xxA/B series** (DSO-2902A/2904A -M2/-M512/-G2/-G512, DSO-2904B-G512): **USB only**, 5.4 V / 6.0 V supply; "M" = 250/500 MSa/s, "G" = 500 MSa/s / 1 GSa/s; suffix "2" vs "512" = number of hardware trigger levels (sequencer states); 8 logic channels (2902A-M: 4 + 8-ch trigger); threshold −1.8…+4.5 V by 36 mV; event counter/delay/pulse-width per level up to 4095; serial triggers (SPI/I²C/RS232) on 512-level models. Program `dso79xx.exe` (+ `Dso59dll.dll`).
2. Logic pod channel D0 doubles as **external clock input** (rising or falling edge selectable) on all models.
3. **Automatic offset/gain calibration** happens in hardware+software: a relay shorts the input to ground, and a **12-bit DAC** is stepped until ground lands at the proper position. It runs "every time push 'GO' button to capture data in first time and change rate every time". No user calibration menu/password is documented; only probe-compensation trimming and a counter "frequency calibration offset".
4. File formats: settings = `.ini` ("self explanatory"), data = `.dso` "binary format"; `default.ini` = factory defaults; `Dsoxx.ini` auto-loaded at start. The A&B manual gives the C source of `vc_savedata/vc_loaddata` (raw dump of 10 "timing" buffers, one byte per sample, bit n = logic channel n).
5. Nothing in the manuals documents: DB-25 pinout, port address selection, ECP, register maps, USB VID/PID, time/div list, trigger modes auto/normal/single by name (only Go/Stop/Force/Autoset), or how repetitive 20 GSa/s sampling works. Those must come from binaries ([DLL] text hints at a 20 GHz…1 Hz rate enum, see §2.4).

---

## 1. Model list and per-model specifications

### 1.1 All model names found

| Model / variant | Source | Status / notes |
|---|---|---|
| DSO-2902/64K [200 MHz] | BH:§Hardware Specifications ~L609 | Only in HTML help. 1–100 MSa/s all-ch, 1-ch 200 MHz (100 MHz logic). CONFIRMED (BH only) |
| DSO-2902/128K, DSO-2904/128K | B:L1052 p27; ARC:L8; BR:L19 | "Dso-29xx_128k sample rate is PLL base, it will get worse accuracy. it is stop to sell now" (B:L1052). |
| DSO-2902/256K, DSO-2904/256K [250 MHz] | B:L431-434 p12 | "*The Model No: DSO-2902/256K & DSO-2904/256K are discontinue from September 2005." |
| DSO-2902/512K, DSO-2904/512K [500 MHz] | B:L476 p13; BR:L66 | |
| DSO-2902/1 Mega, DSO-2904/1 Mega [500 MHz] | B:L526 p14; BR:L115 | "** DSO-2902, DSO-2904 Memory 512K and 1 Mega hardware upgrade to 500MHz, When purchase order from October 2005." (B:L572-573) |
| DSO-2906, DSO-2908 (_256/_512/_1mega) | [DLL] L26-40 only | Board-model enum values exist (dso2906_256=30, dso2908_256=31 …). Not in any manual. INFERRED: 6/8-channel variants or stacked units. |
| DSO-2500 | [DLL] L28 (`dso2500 = 32`) | Not in manuals. |
| DSO-25216A /128K [250 MHz], DSO-25216 | BR:L164-199; RM:L11-14; ARC:L12-14 | 2 analog + 16 logic, USB only ("announce on January 1st, 2005", RM:L14). ARC:L15 says DSO-25216 also supports parallel port (Win98/me). |
| DSO-25200 (128K) | ARC:L19-22 | "This Model hardware support USB interface only / 'No external power source require'". |
| DSO-2902A-M2, DSO-2902A-M512 [500 MHz] | AB:L616 p21; PL:L101 | 2 analog, logic D0–D3 (4 ch) "[8Ch Trigger]". |
| DSO-2904A-M2, DSO-2904A-M512 [500 MHz] | AB:L566 p20 | 4 analog, 8 logic. |
| DSO-2902A-G2, DSO-2902A-G512 [1 GHz] | AB:L515 p19 | 2 analog, 8 logic. |
| DSO-2904A-G2, DSO-2904A-G512 [1 GHz] | AB:L460 p18 | 4 analog, 8 logic. |
| DSO-2904B-G512 [1 GHz] | AB:L461 p18 | Same column as 2904A-G512 but deeper memory (8M/4M analog, 2M logic). |
| DSO-2908A/B | ABH:§Associates Contents ~L127-136 | "One flat cable connect two dso2904A/B expand to 8 channels oscilloscope name dso2908A/B. The logic analyzer pod is disable in dso2908A/B. It is available since 4,1,2009, This product dso2904 A/B will not allow to expand to dso2908 A/B, if it is before 4,1,2009." (HTML only) |
| Other CD products | ARC, RM | LA-55160, LA-5580, LA-5540, LA-5280/4280, LA-5240/4240, LA-2124, LA-2124A, LA-2132, LA-2164, PG-32200K/M, PG-32400K/M. Not scope models. |

**Naming key (A&B)** — CONFIRMED by the spec tables: the column "Trigger Level (Universal)" reads `512 | 2` under the `-G512 | -G2` (and `-M512 | -M2`) columns (AB:L482, L534, L585, L635), and AB:L1111-1127 p40 groups "2 Trigger Levels" = {2904A-G2, 2902A-G2, 2904A-M2, 2902A-M2} and "512 Trigger Levels" = {2904B-G512, 2904A-G512, 2902A-G512, 2904A-M512, 2902A-M512}. So **suffix 2/512 = trigger sequencer depth, not memory**. "M" = 500 MHz class, "G" = 1 GHz class (column headers `[500MHz]`, `[1GHz]`).

**No DSO-5xxx/79xx model** is mentioned in any manual. "79xx"/"59xx" occur only as program/DLL names in the A&B cab (`dso79xx.exe`, `Dso59xx.ini`, `Dso59dll.dll`, `out79.dll`, `la2232dll.dll`) — INFERRED internal code names for the A&B generation.

### 1.2 B-series (parallel port) specifications

All CONFIRMED from B pp12-15 unless noted; BH and BR differences flagged.

| Parameter | 64K (BH only) | 128K | 256K | 512K | 1 Mega |
|---|---|---|---|---|---|
| Header speed class | [200 MHz] | — | [250MHz] | [500MHz] | [500MHz] ** |
| Sampling (all ch) | 1 Sa/s–100 MSa/s | PLL based (B:L1052) | "1Sa/s to 250MSa/s by 1, 2, 5 sequence" (B:L437) | 1 Sa/s–250 MS/s | 1 Sa/s–250 MS/s |
| Sampling (reduced) | 1-ch 200 MHz | ? | — | 2902: "1 Channel 1 Sa/s to 500 MHz"; 2904: "2 Channel 1 Sa/s to 500 MHz" (B:L481) | same (B:L531) |
| Logic sample rate | 100 MHz | ? | (=analog) | "(200 MHz Logic Channel)" B:L483; **BH & BR say 250 MHz** (BH ~L660, BR:L74) | 200 MHz (B:L533); BR:L123 says 250 MHz |
| Record length (pts) | 1K/8K/64K; 1-ch 128K | 128K | "1K/8K/128K/256K" (B:L439) | "1K/8K/128K/512K", "1 Channel 1Mega" (B:L485-487) | "1K/8K/128K/1 Mega", "1 Channel 2Mega" (B:L535-537) |
| Analog BW | DC–30 MHz; 1-ch 50 MHz | ? | DC–80 MHz | DC–80 MHz; "1 Channel DC – 90MHz" (B:L489-491); **BH: 1 Channel DC–100 MHz** | DC–80; 1-ch 90 MHz (B:L541) |
| Ext. clock | up to 50 MHz | ? | "0 to 80 MHz, 200Kohm // 4pF, ± 50V Max." From D0 (B:L438) | same | same |
| Logic BW | DC–40 MHz | ? | DC–80 MHz | DC–80 MHz | DC–80 MHz |
| Trigger delay | 16M / 32M (1-ch) per BH | ? | **BH: "No Support"** (BH ~L596-599); B txt lists 16M/32M for 256K too | "16 Mega Length (32 Mega Length if 1 channel mode)" (B:L511) | same (B:L562) |

Common to all B models (B pp12-14):

| Parameter | Value | Cite |
|---|---|---|
| ADC resolution | "8 Bit" | BR:L69, L118; BR:L15 "Two 8-bit (for DSO-2904 four 8-bit)" |
| Analog channels | 2902: A1, A2; 2904: A1–A4 ("A1, A2, A4, A4" typo in B:L440/L488) | B:L440, L538 |
| Input impedance | "1Mohm // 15pF" @BNC (spec table) — but Coupling section says "1MW \|\| 5pF" (B:L884-888) | B:L442, L884 |
| Max input | "50v (100v Transient)" | B:L443 |
| Sensitivity | "10mv/div to 2v/div" @Probe 1:1 | B:L444 |
| Trigger level | "Positive or Negative Slope adjustable level" — remark "10 Vertical Divisions" | B:L445 |
| Repetitive mode | "Up to 20 GHz" | B:L446 |
| FFT | "80 MHz (Fast Fourier Transform)" | B:L447 |
| Counter | "Max. 7 Digits Resolution" | B:L448 |
| Math | "+,-" | B:L450 |
| Digital channels | 2902: D0–D7 (8ch); 2904: D0–D15 (16ch), Logic Pod | B:L454 |
| Logic input | 200Kohm // 4pF, 50v (100v transient) | B:L456-457 |
| Threshold | "-1v ~ +3v by 50mv step" | B:L458 |
| Trigger qualify | "0,1, X (don't care) settings for all digital channels" | B:L459 |
| Power | "DC/AC Adapter 12V/1A" (2902), "12V/2A" (2904) | B:L462, B:L168 |
| PC interface | "Parallel port / USB 1.1/2.0 — EPP / BPP" | B:L463 |
| Weight / size | 1.4 kg / 2.0 kg; "230mmx135mmx35mm Aluminum Case" | B:L464-465 |
| Accessories | Logic pod, Probe (1:1, 10:1), USB 2.0 Adapter with cable, Parallel cable (IEEE1284), color wires, DC adapter | B:L466-470 |

Clock specification (B p15, L579-603):
- "Sampling Rate: 1 Sa/s to 250 MSa/s or 500 Msa/s." (L582)
- "Time base: 4ns / Division to 20000s / Division displayable" (L583). **BH says "50Pns / Division to 10000s / Division displayable"** (BH ~L827).
- External: "Frequency: up to 80 MHz. External Clock Delay: ~15ns." (L586-587). **BH: "~20ns"** (BH ~L833).
- "Analog channels are 5ns slower than Logic channels." (L590). BH: "Analog channels are 5ns tolerance compare to Logic channels."
- "Setup/Hold Time : Internal Clock: 2/0 ns relative to clock edge. External Clock: 2/0 ns relative to clock edge." (L591-592)
- PC: "a minimum of 128 Mbytes RAM ... 256 Mbytes system RAM will be better." (L595-597)
- BH extra: "Memory size of DSO-2902/1m and DSO-2904/1m are 1 mega (2 or 4) channels, 2 mega(1 or 2) channels." (BH ~L815-817) — i.e., 2904/1M in 2-ch mode has 2M/ch. CONFIRMED (BH).

Internal oscillators (B p27-28, L1051, L1064): "Dso29xx has built high accuracy oscillator 125.000000, 100.000000, 20.000000 MHz." INFERRED: 250 MSa/s = 2×125 MHz or DDR; 500 MSa/s = interleaving two ADCs (reduced-channel mode halves channels) ; 100 MHz → 64K model's 100 MSa/s; 20 MHz possibly for timebase dividers/counter.

### 1.3 DSO-25216A (from brochure BR:L164-199)

1 Sa/s–250 MSa/s (1-2-5), 8 bit; ext clock "1 KHz to180 MHz 200Kohm // 3pF, ± 50V Max." from D0; record 2K/8K/128K; 2 analog (A1, A2) DC–80 MHz (−3 dB); 1 MΩ//15 pF; sensitivity "5mv/div to 2v/div"; math +,−,×,÷; 16 logic ch DC–100 MHz, 200 kΩ//3 pF; threshold "-1.8v to +5.8v by 50mv step"; trigger delay "32 Mega Length"; 12V/1A; "USB (Ver 1.1/2.0) USB Only". CONFIRMED.

### 1.4 A&B series (USB) specifications

From AB pp18-22, PL, ABH. Rows per model.

| Model | Analog ch | Sample rate (internal, 1-2-5) | Record length (pts) | Analog BW | Logic ch / rate / depth / BW | Trig levels | Power |
|---|---|---|---|---|---|---|---|
| DSO-2904A-G512 | 4 | "2Ch 2MSa/s to 1GSa/s" ; "4Ch 1Sa/s to 500MSa/s" (AB:L464-466) | 2Ch 2K/32K/256K/2Mega; 4Ch 1K/16K/128K/1Mega (AB:L470-471) | 2Ch DC–170 MHz, 4Ch DC–125 MHz | 8 / 250 MHz / 512K / DC–100 MHz | 512 | 6V/3.0A |
| DSO-2904B-G512 | 4 | same as above | 2Ch 2K/32K/256K/8Mega; 4Ch 1K/16K/128K/4Mega (AB:L473-474) | same | 8 / 250 MHz / **2 Mega** / DC–100 MHz | 512 | 6V/3.0A |
| DSO-2904A-G2 | 4 | same | (table only lists G512 values; PL:L136-137: 2 ch 1 GSa/s 2Mega, 4 ch 500 MSa/s 1Mega) | same | 8 / 250 MHz / 512K | 2 | 6V/3.0A |
| DSO-2902A-G512 / -G2 | 2 | "1Ch 2MSa/s to 1GSa/s"; "2Ch 1Sa/s to 500MSa/s" (AB:L518-520) | 1Ch 2K/32K/256K/2Mega; 2Ch 1K/16K/128K/1Mega (AB:L524-526) | 1Ch DC–170, 2Ch DC–125 MHz | 8 / **500 MHz** (AB:L545; **ABH says 250 MHz**) / 1Mega / DC–100 MHz (**ABH: DC–80 MHz**) | 512 / 2 | 5.4V/2.4A |
| DSO-2904A-M512 / -M2 | 4 | "2Ch 50MSa/s to 500MSa/s"; "4Ch 1Sa/s to 250MSa/s" (AB:L569-571) | 2Ch 2K/32K/256K/1Mega; 4Ch 1K/16K/128K/512K | 2Ch DC–125, 4Ch DC–60 MHz | 8 / 125 MHz / 256K / DC–50 MHz | 512 / 2 | 6V/3.0A |
| DSO-2902A-M512 / -M2 | 2 | "1Ch 50MSa/s to 500MSa/s"; "2Ch 1Sa/s to 250MSa/s" (AB:L619-621) | 1Ch 2K/32K/256K/1Mega; 2Ch 1K/16K/128K/512K | (table says "2Ch DC-125MHz / 4Ch DC-60MHz", copy-paste; PL: 1 ch 125 MHz, 2 ch 60 MHz) | "D0 – D3 (4ch) [ 8Ch Trigger]" / 125 MHz / 256K / DC–50 MHz | 512 / 2 | 5.4V/2.4A |

Common A&B values (CONFIRMED, AB pp18-22):
- Ext clock: "0 to 100 MHz for logic analyzer / 10 to 100 MHz for analog channel / 200Kohm // 4pF, ±50V Max." From Channel D0 (AB:L467-469).
- Input impedance "1Mohm // 15pF"; "±50v (±100v Transient)"; **Sensitivity "10mv/div to 4v/div" @Probe 1:1** (AB:L481) — but the V/div list in the same manual stops at 2 V (AB:L427) → contradiction.
- Repetitive "Up to 20 GHz"; FFT 150 MHz (G) / 110 MHz (M); counter 7 digits; math +,−.
- Logic: 200Kohm // 4pF; "Threshold Voltage -1.8v ~ +4.5v by 36mv step" (AB:L499). INFERRED: 6.3 V / 36 mV ≈ 175 steps → 8-bit DAC code range.
- "PC Interface USB 1.1/2.0"; weight 1.8 kg (2904A/B-G) or 1.4 kg; size "220mm x 142mm x 40mm" (AB:L506) — **ABH says 230mmx135mmx35mm**.
- Probes: "calibrated 300MHz probe with (x1, x10). 10pF input Capacitance." (AB:L125)
- Clock spec (AB p22, L667-689): "1 Sa/s to 500 MSa/s for DSO-2902A-G2, DSO-2902A-G512, DSO-2904A-G2, DSO-2904A-G512, DSO-2904B-G512. 1 Sa/s to 1 GSa/s for reducing channel mode. 1 Sa/s to 250 MSa/s for DSO-2902A-M2, DSO-2902A-M512, DSO-2904A-M2, DSO-2904A-M512. 1 Sa/s to 500 MSa/s for reducing channel mode. Time base: 50ps / Division to 10000s / Division displayable." External: "0 to 100 MHz for Logic Analyzer. 10 to 100 MHz for Analog channel. External Clock Delay: ~10ns". "Analog channels to channels skew are 1ns. Analog channels are 5ns tolerance compare to Logic channels. External Clock: 2/0 ns relative to clock edge." RAM "minimum of 256 Mbytes ... 1 Giga Bytes ... better."
- Note the reduced-channel mode lower limit: G = 2 MSa/s, M = 50 MSa/s (i.e., interleaved mode only for fast rates). INFERRED: below that the software uses normal mode.

PL quick sheet (PL:L115-143) restates per-model rate/memory/BW pairs, e.g. "DSO-2904B-G512: 2 kanały: próbkowanie 1 GSa/s, pamięć: 8Mega, pasmo 170MHz / 4 kanały: próbkowanie 500 MSa/s, pamięć: 4Mega, pasmo 125MHz". Logic rates (PL:L152-156): M models 125 MHz; 2902A-G 500 MHz; 2904A/B-G 250 MHz. Logic memory (PL:L157-161): M 256K; 2902A-G 1Mega; 2904A-G 512K; 2904B-G512 2 Mega. Trigger sequence count (PL:L167-170): 2 or 512. Power (PL:L174): "6V/3.0A (modele DSO-2904) lub 5.4V/2.4A (modele DSO-2902)".

---

## 2. Front-panel settings that map to hardware

### 2.1 Vertical

- **Probe attenuation**: 1X, 10X, 100X, 1000X (B:L866; AB:L391). CONFIRMED. ([DLL] `p_attn` attn_1=0, attn_10=1, attn_100=2, attn_1000=3.)
- **V/div** ranges (B:L872-877, L902-906 p22-23; AB:L398-430 p16-17), "Each V/Div step follows in a 1-2-5 sequence":
  - 1:1 — 10mV, 20mV, 50mV, 100mV, 200mV, 500mV, 1V, 2V
  - 10:1 — 100mV … 20V
  - 100:1 — 1V … 200V
  - 1000:1 — 10V … 2000V
  - i.e. **8 hardware gain steps** (10 mV–2 V/div at the BNC); the probe factor is display-only scaling. INFERRED. ([DLL] `s_val` enum runs mv10=0 … mv2000=7 … mv10000000=17 — the extra codes are the probe-scaled values. A&B spec's 4 V/div not in list.)
- **Coupling** AC / DC / GND (B:L879-889; AB:L405-414): "In the AC setting ... filtering out frequencies below 10 Hz. The input impedance is 1MW || 5pF." "In the GND setting, both the input and the A/D converter are connected to ground ... Use for setting the Ground reference point on the display or if calibrating the DSO board." CONFIRMED. ([DLL] `cp_val` ac=0, dc=1, gnd=2.)
- **Offset** (B:L908-916 p23; AB:L433-442 p17): "This parameter offsets the input signal in relation to the digitizer ... The input voltage range is the offset +/- 5 divisions. ... Data outside the input range is clipped and stored as either the max or min input value. The offset references the 0.00V point (GND) for the input channel." Set by dragging the Ground Point Tick Mark or the scroll-bar "elevator". Worked example differs: B "usable range would be 6.00V to -4.00V" (correct), AB "5.00V to -5.00V" (error). INFERRED: vertical screen = **10 divisions = full ADC range** (8 bit → 25.6 codes/div). ([DLL] `VoffDex: 3-252 set offset (ground position)` — ground position expressed in ADC codes 3…252, consistent with an 8-bit 0–255 scale.)
- Channel display on/off; "However the data is still acquired from that channel unless transfer is turned off." (B:L751-752). INFERRED: a per-channel "transfer" flag exists ([DLL] `Trans: set 1 alway`).

### 2.2 Horizontal / timebase / memory

- Sample rate sequence: "1Sa/s to 250MSa/s by 1, 2, 5 sequence" (B:L437); A&B similar with 500 MSa/s / 1 GSa/s tops. A complete list is **not** printed in any manual. From the 1-2-5 statement, CONFIRMED-by-rule list for B: 1, 2, 5, 10, 20, 50, 100, 200, 500 Sa/s, 1k…500k, 1M, 2M, 5M, 10M, 20M, 50M, 100M, 250M (note 250 is not 1-2-5; table literally says "to 250MSa/s"), 500M (reduced mode).
- Cross-check [DLL] `ClkRate` enum (outside assigned list, L114-150): ghz020=0 (20 GHz), ghz010, ghz005, ghz004, ghz002, ghz001, mhz800, mhz500, mhz400, mhz250, mhz200, mhz100, mhz050, mhz020, mhz010, mhz005, mhz002, mhz001, khz500, khz200, khz100, khz050, khz020, khz010, khz005, khz002, khz001, hz500, hz200, hz100, hz050, hz020, hz010, hz005, hz002, hz001 (36 values, index 0…35). Rates ≥ 1 GHz (and 800/400 MHz) are presumably repetitive-mode only — INFERRED.
- Time base range: B "4ns / Division to 20000s / Division"; BH and AB "50ps / Division to 10000s / Division displayable". Horizontal division count **not stated**.
- Memory options (record length) per model: see §1. B: 1K/8K/128K/256K|512K|1M. A&B: 1K/16K/128K/max (2K/32K/256K/max in reduced mode). [DLL] `MemMode` 6=1k, 7=8k, 8=128k, 9=256k; `ABufLen` 1024, 8192, 128000, 256000 (note 128000/256000, not 131072/262144).
- One-channel / reduced-channel mode: 2902 (B) 1-channel 500 MSa/s with double memory; 2904 (B) "2 Channel" 500 MSa/s; A&B "reducing channel mode" doubles rate and memory and raises BW (125→170 MHz G, 60→125 MHz M). Which channel(s) remain in reduced mode is **not stated**. Trigger dead time doubles in reduced mode (AB:L1231).
- **Capture by software** (AB:L975-984 p35; BH ~L1605-1636; ABH): at low rates (100 Hz…1 Hz) the hardware fills the buffer slowly with the screen frozen; an option switches to software (PC-polled) capture, which "will lost trigger function". "Caution: don't run other program when use this function, and use fast computer to get high accuracy." CONFIRMED (also present in B HTML help, absent in B txt).
- **Multi-window / multi-buffer** ("Timing menu", B:L805-814 p20; AB:L340-352, L996-1005): "Data1-10 to timing by point ... let user have 128k*10 or 256k*10 memory size"; "Data1-10 to timing by auto ... the sequence is 10,9,8,7,6,5,4,3,2 then 1". A&B: "Data1- 4 to timing by point ... 1 Mega*4 memory size", auto sequence "4,3,2 then 1". Purely software (successive captures stored in PC RAM): "the method is software continue capture data to these 10 timing" (B:L404-405). The B txt says "dso29xx now is 512K size ... 5.12 mega", BH says "256k ... 2.56 mega ... (it need 512 mega system memory or more)".
- Display magnification: B "from 1/200X to 1X to 50X" (B:L600); AB "from 1/1000X to 50X" (AB:L693).
- "Save data after capture: It saves to hard disk from 10 -1000 times." (AB:L745)

### 2.3 Trigger

**B series (dso29xx.exe):**
- Trigger level: "Positive or Negative Slope adjustable level" over "10 Vertical Divisions" (B:L445). Two levels shown: "The active Trigger Level(s) are displayed here with Level 1 displayed to the right of level 2." (B:L308-309). INFERRED: hardware has two analog comparator/trigger levels (or one per window edge).
- Sources: [BR] "Innovative cross triggering: Logic analyzer channels can trigger the analog channels and vice versa." (BR:L18); "The logic analyzer can act as an 8 (or 16) channel pattern trigger input for the DSO. or the oscilloscope can trigger the logic analyzer when an analog signal crosses threshold." (BR:L44-45). [DLL] `TrigCh` aCH0…aCH7 and `TrigSlope` 0=rising, 1=falling.
- Logic trigger word: "The Trigger word can set 0,1, and X (don't care), example: 00xx1100 The right word is logic channel0,left word is logic channel 7." (B:L1017-1018 p25). View menu: "Trigger word Set Trigger word for digital channel D0-D15." (B:L731). [DLL] encodes as two bytes per 8 channels: `TrigWd1A` = value, `TrigWd1B` = don't-care mask ("if trigger word= 1111xxxx then TrigWd1A=11111111:TrigWd1B =00001111"; "11xxxx10 → TrigWd1A=11111110:TrigWd1B=00111100"). In both examples TrigWd1B has a 1 exactly where the word has X (1111xxxx → 00001111; 11xxxx10 → 00111100), so **B bit = 1 means don't care**, and A holds 1 in X positions (A = word with X→1). TrigWd2A/B for 2904 (D8–D15).
- Trigger position / pre-trigger: "The Trigger Cursor is a vertical cursor that defines the actual trigger position within the data buffer ... Pre and post trigger information are directly related to the Trigger Cursor position." (B:L326-328). BR: "Continuously variable pre-/post-trigger view." [DLL] `TrigPos: 0-256k`.
- Trigger delay: "16 Mega Length (32 Mega Length if 1 channel mode)" (B:L461). INFERRED: a 24/25-bit post-trigger sample counter; how it is set in UI is not described.
- Trigger modes: only "Go" (start/stop toggle: "Pressed means Start capture, un-pressed means stop capture", B:L740) and Autoset ("Automatic setup parameters for capture", B:L742). No auto/normal/single wording in B. [DLL] mentions "auto trigger mode" and `ForceTrigger` ("hardware auto generate a proper trigger when you can't get trigger in auto trigger mode").
- Trigger status states ([DLL] L289-292, x-ref): 6 = triggered and buffer filled; 0,1,4,5 = pre-trigger wait; 3 = after pre-trigger, has not seen trigger word; 2 = post-trigger wait, filling buffer.
- No advanced triggers (pattern count, sequencer, serial) in B series.

**A&B series (dso79xx.exe)** — AB pp40-55, ABH §Trigger menu:
- Toolbar: Go (start), Stop, Autoset, and "Force hardware to get capture data even trigger has not happen." (AB:L447-452).
- "This DSO29xxA/B support 2, 512 trigger levels. Depend on which model user bought it. All trigger source can come from analog channel A1~A3 or 8 channel logic analyzer." (AB:L1176-1177) ("A1~A3" likely typo for A1~A4 — INFERRED).
- Level structure: "Every trigger level support ' if xx happen yy times then next level else go to level 0'." (AB:L1180). Table (AB:L1109-1129): "4095 event counter/every level", "1 to 4095* (1 sec to 10nsec) delay time /every levels", "width pulse detect from <15 nsec to 4095 sec / every levels", "trigger before delay (YES)"; SPI/serial(RS232)/I²C = NO on 2-level models, YES on 512-level models; "It is universal trigger structure."
- Per-level options (AB:L1181-1186): "Event: allow trigger happen after match trigger condition max 4095 times delay: wait 1 to 4095*(1 sec to 10nsec)." "<Pulse Width: Detect pulse width small than xx sec." ">Pulse Width: ... big than xx sec." Logic "Enter" (false→true, "trigger when pattern matches") / "Exit" (true→false, "trigger when pattern stops matching") (AB:L1148-1158).
- Word editing: "You can edit all 8 channels at a time. Edit the pattern: The LSB is to the right. Each bit can be set to '0', '1' or 'x'" (AB:L1154-1156).
- Timing constraint: "The dead time of trigger level to next level is 7-10 clocks. The dead time should be double when it is selected reducing channel mode." (AB:L1230-1231). "system need 7 clock dead time to turn level to level, so it can set 240nsec and 140nsec instead [of 300/200]" (AB:L1246-1247).
- Serial trigger: "7 kind of serial trigger can be selected" (AB:L1189). Described ones:
  1. Width bit (word repeated n=1–4095 times; plus delay n=1–4095 × 10 ns…1 s = "TRIGGER BEFORE DELAY") — works on all models (2 levels).
  2. Width-bit sequence (e.g. 33→55→77) — 512-level only.
  3. Width bit with timing (sequence with inter-word timing windows) — 512 only.
  4. Width bit by rising (falling) clock: "channel 7 default as clock. channel 0~6 as data" — 512 only.
  5. 1 Bit data by rising clock (SPI): "LA0 default as data, LA1 default as clock, and LA2 default as chip select", LSB-first or MSB-first — 512 only.
  6. I²C: "LA0 default as data, LA1 default as clock in I²C format. Level 0 ~ 1 is I²C start format." "I²C need 73 trigger levels to complete trigger. That is why DSO29XXA/B need design 512 trigger levels." (AB:L1310-1321).
  7. RS232 is named in the capability table but no section describes it.
  INFERRED: all serial triggers are compiled by software into the generic level sequencer (each level = word/mask + count + delay + width condition + next/fail state).
- Trigger group check: "Select which base you want to edit in." (AB:L1188).

### 2.4 Repetitive (equivalent-time) sampling 20 GSa/s

- Only stated as a spec line: "Repetitive Mode Up to 20 GHz" (B:L446; AB:L483), "20 GHz repetitive mode sample rate" (BR:L26). **No description of mechanism, applicable rates or restrictions** in any manual/HTML. INFERRED: random/sequential equivalent-time sampling using trigger-to-clock phase measurement, giving effective rates 20/10/5/4/2/1 GHz and 800/400 MHz (per [DLL] ClkRate enum), valid only for repetitive signals with stable trigger. Needs binary analysis.

### 2.5 External clock & logic threshold

- "Clock source: Select internal clock or external clock (D0 channel), set rising or falling edge id set external clock." (B:L805-806; AB:L996-997). "For synchronous data captures, external clock sources can be connected to the D0 channel." (B:L220-221). [DLL] clk_int=0, CLK_EXT_RISING=3, CLK_EXT_FALLING=4 (values 1,2 unexplained).
- Threshold: B −1 V…+3 V by 50 mV ([DLL] `v_tshd: 0-80 set –1 to 3v threshold voltage` → code = (V+1)/0.05, CONFIRMED consistent); `v_tshd2` for 2904 (second pod byte has its own threshold). A&B −1.8…+4.5 V by 36 mV. Whether threshold is per-8-channel group in A&B is not stated.

---

## 3. Calibration

| Item | What the docs say | Cite |
|---|---|---|
| Automatic offset/gain calibration | "This oscilloscope of DSO-29xx has built in automatic calibration system include hardware and software. in theory, user don't need use any instrument to adjust and calibration even after long term period using." | B:L1477-1479 p45; AB:L1732-1735 p72 |
| Mechanism | "DSO-29xx use a high accuracy 12 bit d/a converter to instead it when every time push 'GO' button to capture data in first time and change rate every time. ... our DSO-29xx has a relay short to ground then capture data. it will use 12 bit d/a converter to adjust the level until DSO-29xx can capture ground level at proper position. the same is true for amplifier adjust." | B:L1487-1494; AB:L1742-1749 |
| Test result table | Cha1, 10 mV/div…1 V/div, inputs ±4 div (−40 mV→−40.4 mV … 4 V→3.96 V). AB/BH/ABH have "-500 mv" input at 100 mV/div (typo; B txt has −400). | B:L1497-1504; AB:L1751-1758 |
| GND coupling | "connected to ground ... Use for setting the Ground reference point on the display or if calibrating the DSO board." | B:L887-889 |
| Probe compensation | "1) Connect the scope probe Ground Connection to the BNC GND. 2) Hold the probe's tip against the calibration point on the BNC center Hole. 3) A Square wave signal should appear on the screen. 4) Adjust the probe calibration until a true square wave ..." ; "important that this calibration be made at least twice a year" | B:L608-613, L227-228; AB:L700-706 |
| Counter | "It also has frequency calibration offset. user need use atomic clock to make sure you have a extra high accuracy clock to calibrate." | B:L1056-1057; AB:L907-909 |
| Trigger position | "DSO-29xx use software let trigger position always lock in 100% accuracy position" (software correction). | B:L1520-1521 |
| Bandwidth check | 600 mVpp sine 1 Hz–80 MHz → result 598–602 mVpp. | B:L1515-1516 |
| LA trigger test | LA-55160 pattern generator words 01010101 / 00001111. | B:L1528-1530 |

- **Not documented**: an "adjust" menu, password, factory calibration file name, or where calibration constants are stored. INFERRED candidates: `default.ini`, `Dso29xx.ini` (B cab, ~225 KB each) and `Dso59xx.ini` / `default.ini` (A&B cab, ~850 KB) are unusually large for plain settings → probably contain calibration/lookup tables. [DLL] mentions `AdjAddr: calibration trigger position tolerance` (L241) and a `TestAd` routine (L395).
- INFERRED: the "12-bit DAC" drives the analog offset (VoffDex 3–252 being the UI-level 8-bit position, mapped through calibration to 12-bit DAC codes); calibration repeats on first GO and on every sample-rate change (implies offset depends on rate / ADC mode, e.g., interleave).

---

## 4. File formats

| Item | Detail | Cite |
|---|---|---|
| Data file | `.dso`, "data stored in binary format." | B:L639-641, L675-676 |
| Load data | "loads a full data file (.dso), with a setting file (.ini) together." | B:L639 |
| Load data option | "loads a data file (.dso), depend on the select of A1,2,3,4 or D0-D15." (A&B: D0~D7) → per-channel load | B:L640; AB:L729 |
| Settings | `.ini`, "should be self explanatory"; Load/Save setting; "Load Default Setting: Load default.ini to load parameters to factory defaults."; "Auto save settings: Auto load Dsoxx.ini setting file on program start run to set all configuration." | B:L643-647, L672-673 |
| Filename rule | "up to eight characters and an extension of up to three characters" | B:L683-685 |
| FFT | "To save FFT data go to File Save and choose a file type of 'FFT'." | B:L946 |
| Excel / text export (A&B only) | "Transfer data to excell: Export data to excell programs format." "Save Data(text format) Export data to text format." Dialog: select individual group or all channels, base (radix), start/end address. | AB:L732-733, L807-817 |
| Print | Print / Print Setup | B:L648-649 |
| Mass save | "Save data after capture: It saves to hard disk from 10 -1000 times." | AB:L745 |

**Binary layout from vendor source** (AB:L751-784 p24-25; identical in ABH; absent from B txt and BH):

```c
_declspec(dllexport)void _stdcall vc_savedata (uchar board_model,uchar *buflogic0, int length ,LPSTR sfile)
  ... if (dso2902_64|dso2902_128|dso2902_256|dso2904_64|dso2904_256) kk=257;
      if (dso2902_512|dso2904_512) kk=513;
      if (dso2902_1mega|dso2904_1mega) kk=1025;
  for(ii=0;ii<10;ii++) { result = fwrite( &buflogic0[1024*kk*ii], length, 1, fp ); }
_declspec(dllexport)void _stdcall vc_loaddata (uchar *buflogic0, int length ,LPSTR sfile,int position)
  fseek(fp ,length*position,0); fread( &buflogic0[0], length, 1, fp );
```
"Every binary code describes 1 channel. For example 00110001 data mean channel 0 is high, channel 1 is low...etc at first record." (AB:L754-755).

CONFIRMED-derived facts: file = 10 consecutive records of `length` bytes (one per multi-window "timing"); in-memory buffer stride per timing = 1024·kk bytes (263 168 / 525 312 / 1 049 600) i.e. depth+1K slack; one byte per sample, bit n = logic channel n (LSB = D0). `position` selects record 0–9 on load. Note this code is for the **B-generation board models** (dso2902_64 … dso2904_1mega) even though printed in the A&B manual. Analog channel files presumably the same with 8-bit ADC samples — INFERRED. No header, no metadata in the file — INFERRED from code (settings live in the companion `.ini`).

---

## 5. Hardware: connectors, cables, interface, installation

### 5.1 Connectors / pods
- Analog: BNC per channel; "two standard BNC probes, one for each Analog input channel" (B:L216-217). Probe cal point "on the BNC center Hole" (B:L610) — INFERRED: a calibration square-wave output exists near the BNC (unclear).
- B logic pod: "The Logic Analyzer Pod has inputs for 16 channels, D0 channel is the external clock input, and 4 ground points." (B:L219-220). Markings: "D0-D7 Channel data inputs for dso2902. D0-D15 Channel data inputs for dso2904. GND Signal ground connection." (B:L234-237). Item list: "Logic Pod X 1. (each Logic Pod 8 channel, DSO-2904 X 2 Pod)" (B:L162).
- A&B logic pod: "inputs for 8 channels, D0 channel is the external clock input, and 3 ground points." (AB:L161-162); "(DSO-2902A-M2 & M512 support D0 ~ D3 only)." (AB:L176).
- Clip wires accept posts "up to 0.64 mm (0.025 in)" (B:L241).
- **Pod connector pinout: not documented anywhere.**
- DSO-2908A/B: two 2904A/B joined with "One flat cable" (ABH). Connector not described.

### 5.2 PC interface (B series)
- Cable: "D-Sub 25 PIN Cable 125 CM (Male ⇔ Female) X 1. [AWM style 2990 80℃ 30V VW-1 IEEE 1284 compliant]" (B:L165-166). A straight-through M–F DB-25 extension → device has a DB-25 female?/male — INFERRED: device side is a DB-25 (likely female, since PC side is female and cable is M–F straight).
- "1) Sets parallel port to EPP or BPP Mode (prefer to EPP) 2) Locate an available parallel port. 3) Connects included parallel port DB-25 cable to DSO. 4) Plug in power source from +12V/1A Adapter. ... 5) Waiting for control software turn on." (B:L176-181). Interface column: "EPP / BPP" (B:L463). ECP not mentioned. BIOS details, port address (378/278/3BC) not mentioned in manuals; [DLL] `FindHardware` "can let program auto detect printer port address and model of dso scope" and there's a `Findport` routine (x-ref).
- **DB-25 pinout: not documented.**
- USB for B series = external "USB 2.0 Adapter with cable" (B:L167): "An optional USB 2.0 adapter is available for the DSO-29xx series . It allows you to run the Digital Storage Oscilloscope from the USB port (both USB 1.1 & USB 2.0 version) of your computer instead of the Parallel Port interface." (B:L1027-1029). Install: USB cable PC→adapter, then adapter presumably plugs into the DSO's DB-25 (INFERRED; text only says "Connect the other end of the USB cable to the USB Adapter" B:L189). "Note: The USB 2.0 Adapter support Windows 2000/XP version software." (B:L194) vs readme "Support Windows 98/me/2000/xp (Use USB 2.0 Adapter)" (RM:L10).
- USB driver: `...\USB20driver\win98_ME\gene.inf` (B:L1120) and `...\USB20driver\win2000_XP\gene.inf` (B:L1159, L1192); "dso25216A may be dso29xx or la5000" — same driver shared across Clock-Link products. XP requires "Continue Anyway" (unsigned). INFERRED: the same USB adapter/driver ("gene" = generic) is used for LA-5000, DSO-25216 and DSO-29xx, i.e., a USB-to-parallel-bus bridge emulating the EPP protocol.
- OS: parallel port "Support Windows 98/me only (Use Parallel port interface)." (RM:L9; ARC:L8). INFERRED: the B software uses direct port I/O without an NT kernel driver.

### 5.3 PC interface (A&B series)
- USB only: "Locate an available USB interface (USB 2.0 or USB 1.1 version). 3). Connect the included USB cable to USB interface. 4). Plug in power source from +5.4V / +6.0V DC Adapter." (AB:L140-142). Same `gene.inf` driver path win2000_XP (AB:L1413) ("dso25216 may be dso29xxA/B"); Windows Vista install procedure added (AB:L1458-1483). No Win98 driver in A&B manual.
- Install software: `E:\dso29xx\setup.exe` (B:L200) / `E:\dso29xxA/B\setup.exe` (AB:L149).

### 5.4 Power, LEDs
- B: 12V/1A (2902), 12V/2A (2904). A&B: "Universal Power Supply with DC Adapter 5.4V/2.4A (DSO-2902A Series) or 6.0V/3.0A (DSO-2904A or B Series)." (AB:L128-129).
- "Waiting for control software turn on." (B:L181, L191) — the unit is powered up by software (see §6).
- LEDs: **not mentioned**.

---

## 6. Operation sequence hints

- Software turns the instrument on: B install steps end with "Waiting for control software turn on." (B:L181). [DLL] x-ref: `FindHardware` ("Call it at beginning when load program first ... auto detect printer port address and model of dso scope", takes winversion 0=Win32s, 1=95/98/ME, 2=NT/XP, returns board_model), `PowerOn` ("turn on dso scope power, call it at beginning"), `PowerOff` ("call it at ending when quit program"), `capture` ("set all parameter to hardware"), `EndCapture` (transfer data), `GetTrigStat` (status register). INFERRED start-up: FindHardware → PowerOn → (auto-calibration on first GO) → capture/GetTrigStat loop → EndCapture → PowerOff on exit.
- Auto-calibration runs on first GO and on each rate change (see §3).
- "hardware not found" messages / demo mode: **not mentioned** in any manual or HTML help.
- A&B HTML: "User can again run another dso29xxa program. It allow user run program two time even just one hardware. Every program can work different clock rate,offset ,trigger word..... etc. So,one hardware can used by two user." (ABH §Multi-window ~L519-525; example 100 MHz and 200 MHz clocks). INFERRED: settings are pushed fully on every capture (stateless per capture), so two programs can interleave.
- Auto save: if enabled, `Dsoxx.ini` loaded at program start (B:L646, L699-700).

---

## 7. Other numbers

| Item | Value | Cite |
|---|---|---|
| Vertical divisions | 10 ("10 Vertical Divisions"; offset ±5 div) | B:L445, L910 |
| Horizontal divisions / samples per div / pixels | not stated | — |
| Channel label length | "any alphanumeric string up to fourteen characters" | B:L280 |
| Display filter | "Display Point data1 =(data0+2*data1+data2) /4" | B:L833 |
| Interpolation | "Lines will always be shown when in Sin (X)/X or Filter Interpolation modes." | B:L764-765 |
| Backup/Math | "M1= A1 to A2 Store channel A1 with v/div plus channel A2 with v/div to M1" (A&B: "M1= A1 + A2") ; memory channels M1–M4 | B:L846; AB:L1054 |
| Counter | 7 digits with 256K/512K/1M memory (B); 512K/1M (A&B); BR: "Precision 100 MHz Frequency Counter, up to 7 digital resolution @128K memory" | B:L1055; AB:L907; BR:L31 |
| Jitter analyzer | M1←A1/A2 period jitter, M2← cycle-to-cycle (j1=t2−t1), M3← time-interval (user period) jitter | B:L1067-1095 |
| FFT window types | UI: Triangular, Hanning, Hamming, Blackman-Harris, Rectangular, Wetch [Welch], Parzen; appendix: Hanning, Hamming, Blackman, Triangle, Rectangle | B:L931-932, L1323 |
| FFT points | "256, 512, 1024, 2048, 4096, 8192, 16384 and 33678" (33678 = typo for 32768), "can't exceed memory depth" | B:L1407, L933 |
| FFT depth | "4K, 64K" (4K = 16-bit integer FFT, <75 dB; 64K = floating point) | B:L1458-1463 |
| FFT sources | A1, A2, M1, M2; starts at Cursor A | B:L1404, L937 |
| FFT dB/div | 5, 10, 20, 50 dBm; Mref 0.316 Vpp = 0 dBm (50 Ω) | B:L1440, L1430-1434 |
| FFT brochure | "8K FFT fast display spectrum from 1.22 MHz to 97.6 MHz" | BR:L27 |
| Waterfall | up to 10 FFTs | B:L943 |
| Window table | Hanning −35 dB/1.54/2.14/1.26; Hamming −43/1.30/1.81/1.78; Blackman −61/1.56/2.19/1.27; Triangle −27/1.28/1.78/1.82; Rectangle −13/0.89/1.21/3.92 | B:L1363-1369 |
| Measurements | up to 10 simultaneous; per ANSI/IEEE 181-1977; area, cursors, Vmax/min, p-p, "Average of minimum and maximum voltages", rms, rms(AC), period, duty (rising/falling, midpoint), rise/fall 10–90 & 20–80, pulse width ± at 50%, frequency | B:L965-1008 |
| Multi-window | 10 timings (B), 4 (A&B, 1M×4) | B:L807-814; AB:L340-345 |
| Max target system | "signals on up to 50 MHz microprocessors" | BR:L37 |

---

## 8. Differences between B manual and A&B manual (and the HTML helps)

### 8.1 B (txt) vs A&B (txt)
| Topic | B | A&B |
|---|---|---|
| Interface | Parallel (EPP/BPP) + optional USB adapter | USB 1.1/2.0 only |
| Power | 12 V 1 A/2 A | 5.4 V 2.4 A / 6.0 V 3.0 A |
| Logic ch | 8 (2902) / 16 (2904), 2 pods on 2904, 4 GND | 8 (2902A-M: 4 data + 8-ch trigger), 3 GND |
| Threshold | −1…+3 V / 50 mV | −1.8…+4.5 V / 36 mV |
| Ext clock | 0–80 MHz, delay ~15 ns | logic 0–100 MHz, analog 10–100 MHz, delay ~10 ns |
| Sensitivity | 10 mV–2 V/div | 10 mV–4 V/div (but V/div list still ends at 2 V) |
| Time base | 4 ns–20000 s/div | 50 ps–10000 s/div |
| Magnification | 1/200X–50X | 1/1000X–50X |
| Skew | analog 5 ns slower than logic | ch-ch 1 ns, analog 5 ns tolerance vs logic |
| Trigger | 1 word 0/1/X, slope/level, 16M/32M delay | 2 or 512-level sequencer, counts/delays/pulse width, Enter/Exit, serial triggers, Force button, no delay-length spec |
| Toolbar | Go, Autoset | Go, Stop, Autoset, Force |
| Extra sections | Thumbnail, Dots Connect, View menu "Channel display" | Menu bar, Tool bar, State list, Timing window, Search by cursor/group, Setting up group, Capture by software, Transfer to Excel, Save text, Save after capture 10–1000×, vc_savedata/vc_loaddata source, Vista driver |
| Removed | Win98/ME USB driver section | — |
| Multi-window | 10 × 512K | 4 × 1M (plus a copied 10× section) |
| Offset example | 6.00 V to −4.00 V (correct) | 5.00 V to −5.00 V (wrong) |
| RAM req. | 128 MB / 256 MB | 256 MB / 1 GB |
| Size | 230×135×35 mm | 220×142×40 mm |

### 8.2 B HTML help (BH) vs B txt
- BH adds a **DSO-2902/64K [200 MHz]** column (100 MSa/s; 1-ch 200 MHz; 1K/8K/64K, 1-ch 128K; BW 30/50 MHz; ext clk 50 MHz; logic BW 40 MHz) and omits the 1-Mega table (replaced by the note "1 mega (2 or 4) channels, 2 mega(1 or 2) channels").
- BH 256K table: ext clock "UP to 80MHz", **"Trigger Delay: No Support"**.
- BH 512K: 1-ch BW **DC–100 MHz** (txt 90 MHz); logic **250 MHz** (txt 200 MHz).
- BH clock spec: time base "50Pns / Division to 10000s"; ext clock delay **~20 ns** (txt ~15 ns); skew "5ns tolerance".
- BH multi-window: "256k ... 2.56 mega ... (it need 512 mega system memory or more)" vs txt "512K ... 5.12 mega".
- BH contains A&B-style sections not in the B txt: Setting up group, Setting up the state window, Search by cursor, Search by group, **Capture by software**.
- BH lacks: page breaks; Item checklist; the vc_savedata code.

### 8.3 A&B HTML help (ABH) vs A&B txt
- ABH adds **DSO-2908A/B** (two 2904A/B via flat cable, logic pod disabled, units after 2009-04-01) to Associates Contents.
- ABH adds the **"run program two times on one hardware"** multi-window text and screenshots (manual45/46.JPG).
- ABH 2902A-G column: logic **BW DC–80 MHz and 250 MHz** sample rate (txt: DC–100 MHz, 500 MHz; PL: 500 MHz).
- ABH size 230×135×35 mm (txt 220×142×40 mm).
- Otherwise the text is the same (incl. same typos).

---

## 9. Open questions / contradictions

1. **Logic sample rate (B 512K/1M)**: 200 MHz (B txt) vs 250 MHz (BH, BR). And BR headline "Eight ... 250MHz logic analyzer channels".
2. **1-channel BW (B 512K)**: 90 MHz (txt) vs 100 MHz (BH).
3. **Trigger delay on 256K**: 16M/32M (B txt) vs "No Support" (BH). Which hardware revisions have the delay counter?
4. **Ext clock delay**: ~15 ns (B), ~20 ns (BH), ~10 ns (AB).
5. **Time base minimum**: 4 ns/div (B) vs 50 ps/div (BH, AB) — the latter presumably counts repetitive mode.
6. **A&B max sensitivity 4 V/div** vs V/div list ending at 2 V/div (same doc). Is there a ninth gain step on A&B?
7. **Input capacitance**: 15 pF (spec tables) vs 5 pF (coupling section).
8. **2902A-G logic**: 500 MHz/DC–100 MHz (AB txt, PL) vs 250 MHz/DC–80 MHz (ABH).
9. **2902A-M BW rows** copy "2Ch/4Ch" labels from the 4-channel model.
10. **A&B trigger sources "A1~A3"** — likely A1~A4 typo; can analog channels feed every sequencer level?
11. **Which channels survive reduced-channel mode** (A1 only? A1+A3 on 2904?) — not stated.
12. **Repetitive 20 GSa/s mechanism**, valid rates and restrictions — not documented at all.
13. **B trigger word for D8–D15** — B txt describes only ch0–7 (example 8 bits) though 2904 has 16; [DLL] has TrigWd2A/B for 2904.
14. **Two trigger levels in B** ("Level 1 … level 2" tick marks): what is level 2 (window trigger? second channel?).
15. **Trigger modes auto/normal/single** are never named in the manuals (only [DLL] mentions "auto trigger mode").
16. **Clock source enum gaps** ([DLL] 0, 3, 4 used; 1, 2 unknown).
17. **Calibration storage**: where the DAC offset/gain results live (INI? EEPROM? recomputed every time?). Large INI files (225 KB B, 850 KB A&B) suspicious — check contents.
18. **DB-25 pinout, device-side connector gender, pod connector pinout, USB adapter chip / VID:PID** — absent from all docs.
19. **BPP vs EPP protocol differences** and port address selection — absent (only "auto detect" in [DLL]).
20. **64K model and dso2906/2908/dso2500 enums** — 64K appears only in BH/[DLL]; 2906/2908 only in [DLL] (and DSO-2908A/B in ABH, which is a different, A&B-era product).
21. **vc_savedata** uses B-generation model constants but appears in the A&B manual — A&B file format may differ (A&B depths up to 8M don't fit kk≤1025).
22. **Memory figures** 128000/256000 ([DLL] ABufLen) vs "128K/256K" and kk=257 (257 KiB stride): exact sample counts per depth need binary confirmation.
23. **Multi-window memory**: B txt "512K×10 = 5.12M", BH "256K×10", timing menu "128k*10 or 256k*10" — documentation lag across revisions.
24. Manual page count: assignment says 92 pages for the B manual; the text has 46 printed page numbers.
