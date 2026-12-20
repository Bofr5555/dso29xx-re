# DSO-29xx / DSO-59xx settings file (`*.ini`) format

This is static analysis only. No vendor code was run. Line numbers are 1-based and count CRLF lines.
Labels used below:
- **CONFIRMED**: you can see it directly in the files, or in the vendor's DLL-kit source `input/dso29xxb/DSO29XXDLL/DSO29DLL_cab/Module1.bas`, or in the exe string tables under `reports/app/strings/`.
- **INFERRED**: my interpretation.

Helper scripts and full outputs are in `reports/app/ini/` (see section 9).

## 0. Files

| file | date | lines | bytes | md5 | app that writes it |
|---|---|---|---|---|---|
| input/dso29xxb/dso29xx_cab/Dso29xx.ini | 2005-12-23 | 33384 | 225522 | 802b60fd… | dso29xx.exe (B) |
| input/dso29xxb/dso29xx_cab/default.ini | 2005-11-15 | 33384 | 225566 | ef48cd49… | dso29xx.exe (B) |
| input/dso29xxb0070814/dso29xx_cab/Dso29xx.ini | 2007-08-13 | 33384 | 225565 | 0cedd17d… | dso29xx.exe (B, 2007) |
| input/dso29xxb0070814/dso29xx_cab/default.ini | 2005-11-15 | 33384 | 225566 | ef48cd49… | **byte-identical** to the B default.ini |
| input/dso29xxa_b/dso79xx_cab/Dso59xx.ini | 2009-05-19 | 89942 | 851172 | ec7f7244… | dso79xx.exe (A&B) |
| input/dso29xxa_b/dso79xx_cab/default.ini | 2009-01-06 | 89944 | 847022 | 0a752bb0… | dso79xx.exe (A&B, older build) |

`find input -iname '*.ini'` finds only these six files.

## 1. Syntax (CONFIRMED)

- The files are plain text with CRLF line endings. They are written with VB6 `Print #`, not `Write #`: strings carry no quotes, and numbers are printed with a sign slot and a trailing blank (`" 0 "`, `"-60 "`, `" 16777216 "`). Booleans are written as `True`/`False`. Every number in all six files is an integer; there are no floats.
- The first three lines are self-contained, in the form `Model=Dso29xx00` / `AutoSavesetting= 0 ` / `AutoLoadsetting= 0 `. The A&B app's strings are `Model=`, `Dso59xx00`, `AutoSavesetting=` and so on. The exe also contains the string `"Model or Version not match!!"`, so the loader checks line 1.
- After that, the layout is a **key line followed by a value line**. Empty lines appear only as fixed group separators, at lines 4, 27, 38, 49, 60, 113, 584, 825, 868 in B. A value line can itself be empty: `munTiming` #3 and #4, `trigserialtext`, `LVDSMODE`, `pPatternMode`, `allmemory`, `Ch_D38..159` in A&B. Those empty values are VB `Empty` or `""` printed.
- Some keys are headers with no value: `state`, `triglevel`, `trigword`, `searchgroup`.
- The bulk sections that come after the settings carry **no key per value**. They are raw value streams whose length is fixed by array dimensions that are compiled into the program.
- Many keys are built at run time as a base string plus an index: `NAME_A`, `CHA`, `BACKCHA`, `Ch_D`, `User color`, `Scolor`, `Trans`. Only the base strings exist in the exe.
- A&B writes the **literal** keys `Cp_val(ii)`, `P_attn(ii)`, `Div(ii)`, `S_val(ii)` and `VOffDex(ii)` for all 8 channels. This is a programmer bug: the loop variable sits inside the string literal. Those keys therefore cannot be used to tell the channels apart, and only position identifies a channel.
- The reader must work by position. Every file in one family has an identical line layout, so a line-by-line `diff` aligns perfectly. The one exception is the last 99 versus 98 "spare" slots in A&B.

## 2. Section map

| section | B lines (all 3 B files) | A&B lines | contents |
|---|---|---|---|
| header | 1–3 | 1–3 | Model, AutoSave, AutoLoad |
| main window and Form2 geometry | 5–16 | 5–16 | `dso29*`/`dso59*` left/top/width/height, `form2left/top` (twips) |
| analog channels | 17–58 (4 ch × 5 keys) | 17–102 (8 ch × 5 keys) | Cp_val, P_attn, Div, S_val, VOffDex |
| trigger and acquisition | 61–134 | 105–170 | TrigCh … tridelay |
| **4 repeated "object" blocks** | 136–247, 248–359, 360–471, 472–583 (112 lines each) | 172–563, 564–955, 956–1347, 1348–1739 (392 lines each) | object, Zoom, Adjaddr, MAdjaddr, cursors, CursorT delay, 8× (NAME_A, CHA, BACKCHA), Ch_D list (B 20 entries, A&B 160 entries) |
| colours | 585–823 | 1741–1979 | `User color 0..47`, `Scolor 0..53, 423..430, 525..532, Scolor(541), Scolor(542)` |
| channel on/off | 826–867 | 1982–2023 | `Trans32`, `Trans 36..39`, `Trans 0..7`, `Trans 16..23` |
| LA trigger words | 869–872 | 2025–2028 | `Trigger word0/1` = `XXXXXXXX` |
| menu and check states | 873–980 | 2029–2136 | PARA_TALL_WIDE, tool bar … Option1 |
| **state-group definitions** | 981–1583 | 2137–2739 | `state` + 8 bus groups + a 161-pair bit map |
| **state symbol table** | 1584–28209 | 2740–37557 | `statedis` + 1024 records (26 lines each in B, 34 in A&B) |
| search group | 28210–28223 | 37558–37571 | `searchgroup` pattern + 4 entries |
| **signal name list** | 28224–28383 | 37572–37731 | 160 names: `Chan D 0..159` (B) or `Chan LA 0..159` (A&B) |
| **display-row table** | 28384–33184 (4801 values) | 37732–42532 (4801 values) | 1 + 160×10 triplets |
| trigvoltage | 33185–33186 | 42533–42534 | `232` |
| A&B only: LA extensions | – | 42535–89751 | la2132mode, 512 trigseq, 512 trigger records, serial trigger, pod modes, … |
| spare | 33187–33384 (99 pairs) | Dso59xx 89753–89942 (95 pairs); default 89747–89944 (99 pairs) | `spare` / `0` |

## 3. Every distinct key: values in every file

This table was generated by `reports/app/ini/keytable.py` from the per-line tables `settings_B.tsv` and `settings_AB.tsv`. Those two files list **every** key/value line with its line number and its value in each file. Keys with an index are folded into one row per family. "x4" means the key occurs 4 times; where values differ between occurrences they are listed in order.

| key (family) | B line(s) | B Dso29xx.ini | B default.ini | B 0070814 Dso29xx.ini | A&B line(s) | A&B Dso59xx.ini | A&B default.ini |
|---|---|---|---|---|---|---|---|
| `Model` | 1 | Dso29xx00 | Dso29xx00 | Dso29xx00 | 1 | Dso59xx00 | Dso59xx00 |
| `AutoSavesetting` | 2 | 0 | 0 | 0 | 2 | 0 | 0 |
| `AutoLoadsetting` | 3 | 0 | 0 | 0 | 3 | 0 | 0 |
| `dsoXXleft` | 5 | -60 | -60 | -48 | 5 | -48 | -48 |
| `dsoXXtop` | 7 | -60 | -60 | -48 | 7 | -48 | -48 |
| `dsoXXwidth` | 9 | 15480 | 15480 | 12384 | 9 | 15456 | 15456 |
| `dsoXXheight` | 11 | 11190 | 11190 | 9312 | 11 | 8904 | 8904 |
| `form2left` | 13 | 3000 | 690 | 708 | 13 | 6132 | 708 |
| `form2top` | 15 | 6300 | 2910 | 2988 | 15 | 4008 | 2988 |
| `Cp_val(n)` | 17..50 (x4) | all 1 | all 1 | all 1 | 17..94 (x8) | all 1 | all 1 |
| `P_attn(n)` | 19..52 (x4) | all 1 | all 1 | all 1 | 19..96 (x8) | all 1 | all 1 |
| `Div(n)` | 21..54 (x4) | all 3 | all 3 | all 3 | 21..98 (x8) | all 3 | all 3 |
| `S_val(n)` | 23..56 (x4) | all 6 | all 6 | all 6 | 23..100 (x8) | all 7 | all 7 |
| `VOffDex(n)` | 25..58 (x4) | all 128 | all 128 | all 128 | 25..102 (x8) | all 128 | all 128 |
| `TrigCh` | 61 | 0 | 0 | 0 | 105 | 0 | 0 |
| `Trigsource` | 63 | 0 | 0 | 0 | 107 | 0 | 0 |
| `TrigSlop(<ch>)` (ACH0..7, chlogic, chlogic1..3) | 65..87 (x12) | all 0 | all 0 | all 0 | 109..131 (x12) | all 0 | all 0 |
| `TrigWd<n>A` | 89..101 (x4) | all 110 | all 110 | all 110 | 133..145 (x4) | all 0 | all 0 |
| `TrigWd<n>B` | 91..103 (x4) | all 0 | all 0 | all 0 | 135..147 (x4) | all 0 | all 0 |
| `v_tshd`,`v_tshd2..4` | 105..111 (x4) | 30,30,0,0 | 30,30,0,0 | 30,30,0,0 | 149..155 (x4) | 79,79,0,0 | 79,79,0,0 |
| `Capture` | 114 | 2 | 2 | 2 | 158 | 2 | 2 |
| `Depth` | 116 | **9** | 7 | 7 | 160 | 7 | 7 |
| `onechannel` | 118 | 0 | 0 | 0 | 162 | **1** | 0 |
| `Rate` | 120 | 8 | 8 | 8 | 164 | 8 | 8 |
| `Rate0..Rate4` (B) / `Rate0` (A&B) | 122..130 (x5) | **2,8,5,7,6** | all -1 | all -1 | 166 | 8 | 8 |
| `ABuflen` (B only) | 132 | **3** | 1 | 1 | - | - | - |
| `BufLen` (A&B only) | - | - | - | - | 168 | 1 | 1 |
| `tridelay` | 134 | 0 | 0 | 0 | 170 | 0 | 0 |
| `object` | 136..472 (x4) | **0**,2,0,0 | 2,2,0,0 | 2,2,0,0 | 172..1348 (x4) | all 2 | all 2 |
| `Zoom` | 138..474 (x4) | 5,5,0,0 | 5,5,0,0 | 5,5,0,0 | 174..1350 (x4) | all 5 | all 5 |
| `Adjaddr` | 140..476 (x4) | all 0 | all 0 | all 0 | 176..1352 (x4) | **206**,0,0,0 | all 0 |
| `MAdjaddr` | 142..478 (x4) | all 0 | all 0 | all 0 | 178..1354 (x4) | all 0 | all 0 |
| `CursorA position` | 144..480 (x4) | **240942**,80,0,0 | 80,80,0,0 | 80,80,0,0 | 180..1356 (x4) | all 80 | all 80 |
| `CursorB position` | 146..482 (x4) | **477744**,560,0,0 | 560,560,0,0 | 560,560,0,0 | 182..1358 (x4) | all 560 | all 560 |
| `CursorT position` | 148..484 (x4) | all 320 | all 320 | all 320 | 184..1360 (x4) | all 320 | all 320 |
| `Screen  position` (2 spaces) | 150..486 (x4) | **240642**,0,0,0 | all 0 | all 0 | 186..1362 (x4) | 20,0,0,0 | 20,0,0,0 |
| `V1 position` | 152..488 (x4) | 10,10,0,0 | 10,10,0,0 | 10,10,0,0 | 188..1364 (x4) | all 10 | all 10 |
| `V2  position` (2 spaces) | 154..490 (x4) | 242,242,0,0 | 242,242,0,0 | 242,242,0,0 | 190..1366 (x4) | all 242 | all 242 |
| `Chname  position` (2 spaces) | 156..492 (x4) | all 0 | all 0 | all 0 | 192..1368 (x4) | all 0 | all 0 |
| `CursorT delay` | 158..494 (x4) | all 16777216 | all 16777216 | all 16777216 | 194..1370 (x4) | **all 33554432** | all 8000 |
| `NAME_A1..8` | 160..538 (x32) | A1..A8 | A1..A8 | A1..A8 | 196..1414 (x32) | A1..A4, **B1A1..B1A4** | A1..A8 |
| `CHA1..8` | 162..540 (x32) | all 1 | all 1 | all 1 | 198..1416 (x32) | CHA2/4/6/8 = **0** in block 1 only (1x28; 0x4) | all 1 |
| `BACKCHA1..8` | 164..542 (x32) | all 0 | all 0 | all 0 | 200..1418 (x32) | all 0 | all 0 |
| `Ch_D<n>` | 208..582 (20/block, x80) | Hexdecimal, Decimal, ASCII, Binary, Chan D 0..15 | same | same | 244..1738 (160/block, x640) | Hex 7-0, Dec 7-0, ASCII 7-0, Binary7-0, USER0, USER1, Chan LA 0..31, then 122× '' | same |
| `User color 0..47` | 585..679 | 48 colours (see 5.3) | same | same | 1741..1835 | same | same |
| `Scolor 0..53,423..430,525..532` | 681..819 (x70) | Scolor 26..53 = 0 | same | same | 1837..1975 | Scolor 26..43 non-zero, 44..53 = 0 | same |
| `Scolor(541)`,`Scolor(542)` | 821, 823 | 12632256, 8388608 | same | same | 1977, 1979 | same | same |
| `Trans32`,`Trans 36..39`,`Trans 0..7`,`Trans 16..23` | 826..866 (x21) | 32,36–39 = 1; 0–7,16–23 = 0 | same | same | 1982..2022 | same | same |
| `Trigger word0`,`Trigger word1` | 869, 871 | XXXXXXXX | XXXXXXXX | XXXXXXXX | 2025, 2027 | XXXXXXXX | XXXXXXXX |
| `PARA_TALL_WIDE check` | 873, 875 | False,**True** | False,False | False,False | 2029, 2031 | False,**True** | False,False |
| `tool bar` | 877 | False | False | False | 2033 | False | False |
| `status bar` | 879 | False | False | False | 2035 | False | False |
| `grid` | 881 | True | True | True | 2037 | True | True |
| `time` | 883 | True | True | True | 2039 | True | True |
| `sample` | 885, 887 | False,False | same | same | 2041, 2043 | same | same |
| `mnuInternal` | 889 | True | True | True | 2045 | True | True |
| `mnurising` | 891, 893 | False,False | same | same | 2047, 2049 | same | same |
| `data2timing` | 895 | False | False | False | 2051 | False | False |
| `data2timingbyauto` | 897 | False | False | False | 2053 | False | False |
| `munTiming` | 899..905 (x4) | True,False,'','' | same | same | 2055..2061 | True,False,'','' | True,False,**False,False** |
| `timingline` | 907 | True | True | True | 2063 | True | True |
| `timingdot` | 909 | False | False | False | 2065 | False | False |
| `timinglinedot` | 911 | False | False | False | 2067 | False | False |
| `thickness` | 913..917 (x3) | True,False,False | same | same | 2069..2073 | same | same |
| `interpolatefilter` | 919 | False | False | False | 2075 | False | False |
| `timingpersistence` | 921 | False | False | False | 2077 | False | False |
| `refreshscreen` | 923 | False | False | False | 2079 | False | False |
| `CheckA1`,`CheckA2` (12 pairs) | 925..971 | all 0 | all 0 | all 0 | 2081..2127 | all 0 | all 0 |
| `Option1` | 973..979 (x4) | True,False,False,True | same | same | 2129..2135 | same | same |
| `state` (header) | 981 | (section 6.1) | | | 2137 | | |
| `statedis` | 1584 | False | False | False | 2740 | False | False |
| `searchgroup` (header) | 28210 | (section 6.3) | | | 37558 | | |
| `trigvoltage` | 33185 | 232 | 232 | 232 | 42533 | 232 | 232 |
| `la2132mode` | - | | | | 42535 | 0 | 0 |
| `triglevel` (header) / `trigseq` x512 | - | | | | 42537 / 42538..43561 | seq[0]=1, others 0 | same |
| `trigword` (header) + 512 × {`Trigger word0` x32, `Trigger value` x5, `Trigger source`, `Trigger number`, `Trigger mode`, `Trigger edge`, `Trigger if`, `Trigger rate`} | - | | | | 43562..87594 (86 lines/record) | all records: word0 = XXXXXXXX ×32, value = 110 ×5, source 0, number 1, mode 0, edge 0, if 0, rate 5 | same, except records 496..511 have word0 = '' (empty) |
| `Triglevelcount` | - | | | | 87595 | 0 | 0 |
| `pserialTrigrate` | - | | | | 87597 | 1 | 1 |
| `pmodeTrigrate` | - | | | | 87599 | 0 | 0 |
| `triggroupword` | - | | | | 87601 | 0 | 0 |
| `trigserialword` | - | | | | 87603 | 0 | 0 |
| `trigserialmode` | - | | | | 87605 | 0 | 0 |
| `trigserialtext`/`trigserialbit` × 522 pairs | - | | | | 87607..89694 | text '' ; bit = 7 for the first 512, 0 for the last 10 | same |
| `trigpulseno` | - | | | | 89695 | 100 | 100 |
| `LVDSMODE` | - | | | | 89697 | '' | '' |
| `pPodMode` ×20 | - | | | | 89699..89738 | **all 1** | all 0 |
| `pPatternMode` | - | | | | 89739 | '' | '' |
| `allmemory` | - | | | | 89741 | '' | '' |
| `bnc` | - | | | | 89743 | 0 | 0 |
| `trigboardsource` | - | | | | 89745 | 0 | 0 |
| `trigserialtype` | - | | | | 89747 | 1 | (absent) |
| `trigserialorder` | - | | | | 89749 | 0 | (absent) |
| `trigla_scope` | - | | | | 89751 | 0 | (absent) |
| `spare` | 33187..33383 (99) | 0 | 0 | 0 | 89753..89941 (95) / default 89747..89943 (99) | 0 | 0 |

## 4. Interpretation of the settings keys

| key | interpretation | basis |
|---|---|---|
| Model | Model/version tag. `Dso29xx00` (B) or `Dso59xx00` (A&B). The loader refuses a file whose tag does not match. | CONFIRMED (value, plus the exe string "Model or Version not match!!") |
| AutoSavesetting / AutoLoadsetting | Flags: save settings on exit, load them on start. 0 = off. | INFERRED (from the names) |
| dso29left/top/width/height, dso59… | Main form position and size in twips. B: -60,-60,15480×11190 = -4,-4,1032×746 px at 15 twips/px (96 dpi), i.e. a maximised window on 1024×768. The B 0070814 file has -48,-48,12384×9312 = the same pixel size at 12 twips/px (120 dpi). A&B: -48,-48,15456×8904 = -4,-4,1288×742 px at 120 dpi, i.e. maximised on 1280-wide. | CONFIRMED arithmetic; maximised window INFERRED |
| form2left/top | Position of Form2 (the settings/control panel) in twips. This is the only real difference between the user-saved files and default.ini. | CONFIRMED (diff) |
| Cp_val(n) | Coupling. 1 = DC in every file. | CONFIRMED (enum COUPLE: ac=0, dc=1, gnd=2) |
| P_attn(n) | Probe. 1 = 10:1 in every file. | CONFIRMED (enum ATTENUATE) |
| Div(n) | V/div scroll index before probe scaling. 3 = 100 mV. | CONFIRMED (DIV_ATTEU/divDISPLAY) |
| S_val(n) | Effective V/div code. **B: 6 = 1 V**, which equals Div 3 (100 mV) × 10:1 probe. That matches the kit's divDISPLAY mapping. **A&B: 7 (= 2 V in the B enum) with the same Div=3/P_attn=1.** So the A&B app uses a different S_val or Div scale, most likely shifted by one step, for example an extra 5 mV or 2 mV range at code 0. | B CONFIRMED; A&B shift INFERRED |
| VOffDex(n) | Ground/offset position in pixels. 128 = centre in every file. | CONFIRMED value; meaning per the kit |
| TrigCh | Trigger channel. 0 = analog CH0 (aCH0). | CONFIRMED (enum CHANNELANALOG/CHANNELLOGIC) |
| Trigsource | Trigger source selector (internal, external, logic?). 0 everywhere. | INFERRED |
| TrigSlop(ACH0..7, chlogic, chlogic1..3) | Slope for each trigger channel code (0–7, 36–39). 0 = rising. | CONFIRMED (enum TRIGGERSLOPE, CHANNELLOGIC 36..39) |
| TrigWd1A..4A | Analog trigger level in pixels, one per analog channel (the kit's setlevel: `TrigWdNA = HScroll10 + (VOffDex-128)`, kept between 3 and 253). B = 110: 18 px above centre. At 1 V/div (40 mV/px, pixelvoltage = 400×100 µV) that is about +0.72 V. A&B = 0 (unset). | CONFIRMED formula; voltage INFERRED |
| TrigWd1B..4B | Don't-care mask of the trigger word. 0. | CONFIRMED meaning from the kit comment |
| v_tshd, v_tshd2..4 | Logic threshold. The kit's `set_threshold` displays (60 − v) × 50 mV, a negative sign when v > 60. **B = 30 gives +1.5 V** (a TTL-like level, plausible). **A&B = 79 would give −0.95 V** by the same formula, which is implausible, so the A&B LA (la2132) probably uses a different scale. v_tshd3/4 = 0. | B CONFIRMED formula; A&B INFERRED |
| Capture | 2 = cap_auto (0 = once, 1 = repeat). | CONFIRMED (enum capturemode) |
| Depth | MemMode. 7 = MemMedium (8 k), 9 = MemHuge (256 k per kit comment; the exe menu also offers 64 k–1 M "Digital resolution"). B Dso29xx.ini = 9; the defaults = 7. | CONFIRMED enum |
| ABuflen (B) / BufLen (A&B) | Index into the buffer-length list (1k, 8k, 128k, 256k). **Always equals Depth − 6** (7→1, 9→3). | CONFIRMED consistency |
| onechannel | Single-channel (interleaved) mode flag. 1 in A&B Dso59xx.ini, which also has CHA2/4/6/8 = 0, i.e. only odd channels shown. | INFERRED |
| Rate | Timebase/sample-rate code. 8 in every file (= mhz400 in the kit's RATELIST, but the B app's setrate adds an offset: `ClkRate = HScroll12.Value + 3`, so the stored value may be the scroll value rather than ClkRate). | INFERRED |
| Rate0..Rate4 (B), Rate0 (A&B) | Remembered rate codes for 5 contexts. -1 = never set in default.ini; 2,8,5,7,6 in the user file. These may be per memory depth or per object/view. | INFERRED |
| tridelay | Trigger delay on/off or value. 0. | INFERRED |
| object | Which view object or mode is active. The value occurs in each of the 4 repeated blocks: 0 or 2 in block 1, 2 in block 2, 0 in blocks 3–4. | INFERRED |
| Zoom | 5 = zoom1_1 (1:1). Blocks 3 and 4 = 0 (never used). | CONFIRMED (enum zoomfactor) |
| Adjaddr | Trigger-position calibration/tolerance. 206 in A&B Dso59xx.ini block 1, 0 elsewhere. **This is the only calibration-like value in any file.** | CONFIRMED value; meaning per brief |
| MAdjaddr | A second (manual?) address adjust. 0 everywhere. | INFERRED |
| CursorA/B position | Time cursors. Defaults are screen pixels 80/560, i.e. div 2 and div 14 of 640 px at 40 px/div. In B Dso29xx.ini they are absolute sample indices: 240942/477744, with `Screen position` = 240642, so CursorA = screen + 300 px. | INFERRED |
| CursorT position | Trigger-time marker, 320 = screen centre. | INFERRED |
| Screen  position | Scroll offset into the acquisition buffer. 0 or 20; 240642 when the 256 k depth was used. | INFERRED |
| V1 / V2  position | Voltage cursors, pixel rows 10 and 242. | INFERRED |
| Chname  position | Position of the channel-name labels. 0. | INFERRED |
| CursorT delay | B: 16777216 = 2^24 in every block of every file. A&B: 8000 (old default) and 33554432 = 2^25 (new). Looks like a delay-counter base or offset (delay = value − 2^N, so 2^N means "no delay"), or the maximum of a 24-bit/25-bit hardware trigger-delay counter. | value CONFIRMED; meaning INFERRED |
| NAME_A1..8 | User labels of analog traces. A&B Dso59xx.ini renames 5–8 to `B1A1..B1A4`, i.e. board 1, analog 1–4: the A&B app supports 2 boards × 4 channels. | CONFIRMED value; meaning INFERRED |
| CHA1..8 | Trace visible/enabled flag. | INFERRED |
| BACKCHA1..8 | Background/reference trace flag. 0. | INFERRED |
| Ch_D0..19 (B) / Ch_D0..159 (A&B) | Names of the logic/bus display rows. B: 4 bus formats plus 16 logic bits (`Chan D 0..15`). A&B: 4 bus formats, USER0, USER1, 32 LA bits (`Chan LA 0..31`), rest empty. | CONFIRMED |
| User color 0..47 | The 48 "basic colours" of the Windows ChooseColor palette (16777215 white, 14737632, -2147483633 = &H8000000F = vbButtonFace system colour, 8421504, …). | CONFIRMED values; palette INFERRED |
| Scolor n (sparse indices 0..53, 423..430, 525..532, 541, 542) | Colours of screen elements (traces, grid, cursors, background), as VB BGR longs. | INFERRED |
| Trans32, Trans 36..39, Trans 0..7, Trans 16..23 | Per-channel `Trans` (transon enum: ChOff=0/ChOn=1) array passed to OUT.dll `capture(..., Trans As Byte, ...)`. The indices use the TrigCh code space: 0–7 analog, 16–23, 32, 36–39 logic. 32 and 36–39 are on; the rest are off. | partially CONFIRMED (kit); index mapping INFERRED |
| Trigger word0/1 | 8-character logic trigger patterns (`X` = don't care). | CONFIRMED |
| PARA_TALL_WIDE check … refreshscreen, CheckA1/2, Option1 | Checked states of menu items and option buttons (tool bar, status bar, grid, time axis, internal clock `mnuInternal`, clock edge `mnurising`, timing-view style line/dot/linedot, line thickness 1/2/3, interpolation, persistence). | INFERRED from the names |
| trigvoltage | 232 in every file: a logic or external trigger voltage DAC code? | INFERRED |

## 5. Diffs

### 5.1 B: Dso29xx.ini (2005-12-23) vs default.ini (2005-11-15). 30 hunks, all value changes, no structural change.
- Lines 14/16 form2left/top: 690/2910 → 3000/6300.
- Line 116 Depth 7 → 9. Line 132 ABuflen 1 → 3. Lines 122–130 Rate0..4: -1 → 2,8,5,7,6.
- Line 137 object 2 → 0.
- Lines 145/147/151 CursorA 80 → 240942, CursorB 560 → 477744, Screen 0 → 240642.
- Line 876 PARA_TALL_WIDE check #2 False → True.
- State groups (section 6.1): all 8 groups go from 16 bits wide (`n,15,0..15`) to 8 bits wide (`n,7,0..7`). This accounts for lines 984, 993–1000, 1019, 1028–1035, … 1229, 1238–1245.
- The bulk tables (state symbols, display rows, names) are **identical**.

### 5.2 B 0070814 Dso29xx.ini (2007) vs default.ini
Only lines 6–16 (window geometry and Form2 position at 120 dpi) differ. Everything else is identical to default.ini. The two `default.ini` files are byte-identical.

### 5.3 A&B: Dso59xx.ini (2009-05) vs default.ini (2009-01)
- Lines 14/16 form2 position. Line 163 onechannel 0 → 1. Line 177 Adjaddr 0 → 206.
- Lines 195/587/979/1371 CursorT delay 8000 → 33554432 (in all 4 blocks).
- NAME_A5..8 → B1A1..B1A4 (all 4 blocks). CHA2/4/6/8 → 0 (block 1 only, lines 205/217/229/241).
- Line 2032 PARA_TALL_WIDE #2 → True. Lines 2060/2062 munTiming #3/#4 False → '' (the new build writes Empty).
- State groups: 8-bit (`n,7,0..7`) → 4-bit (`n,3,0..3`), lines 2140–2393.
- Trigger records 496..511 (lines 86220–87572): `Trigger word0` '' → `XXXXXXXX`. The older default never initialised the last 16 records.
- Lines 89700–89738 pPodMode ×20: 0 → 1.
- The tail grows from 99 `spare` slots to `trigserialtype`=1, `trigserialorder`=0, `trigla_scope`=0 plus 95 spares (2 lines shorter). These three keys are present in the dso79xx.exe string table, so default.ini was written by an older build.

### 5.4 B vs A&B (structural)
- A&B has 8 analog channel blocks with the buggy literal `(ii)` keys, against 4 in B. The A&B defaults are S_val 7, TrigWdA 0, v_tshd 79.
- B has `Rate0..4` and `ABuflen`; A&B has only `Rate0` and `BufLen`.
- Ch_D list: 20 entries per block (B) vs 160 (A&B). Repeated object block: 112 vs 392 lines.
- Scolor 26–43 are populated in A&B, zero in B.
- State patterns are 16 bits (B) vs 24 bits (A&B). The searchgroup pattern is 16 vs 32 characters.
- The display table maps its first rows to codes 0–3 (B) vs 16–19, 4, 5 (A&B). See 6.4.
- A&B has a large extra tail of logic-analyzer/trigger keys (42535–89751).

## 6. The bulk sections (none are waveform data and none are calibration)

### 6.1 `state` – bus/group definitions (B 981–1583 = 1 + 8×35 + 322 lines; A&B 2137–2739)
CONFIRMED structure:
- After the `state` line come 8 groups. Each group is a name line followed by 34 integers: `[group index, MSB index (= width-1), 32 bit-slot channel numbers]`.
- B names: `Hexdecimal`=0, `Decimal`=1, `ASCII`=2, `Binary`=3, `Example`=4, `USER1`=5, `USER2`=6, `USER3`=7.
- A&B names: Hexdecimal, Decimal, ASCII, Binary, USER0, USER1, USER2, USER3. These are the *state* names; the display names `Hex 7-0` and so on are in Ch_D.
- Widths: B default 16 bits (slots 0..15), B Dso29xx 8 bits, A&B default 8 bits, A&B Dso59xx 4 bits (slots 0..3). Unused slots are 0.
- After USER3's 34 values come **322 values = 161 pairs `(byte, bit)`**. Read as a VB array (0 To 160), that is one pair per signal row 0..159 plus one extra.
- B: `(0,0)…(0,7),(1,8)…(1,15)`, repeated 10× with period 16, then `(0,0)`. So signal k maps to bit k mod 16, in byte (k mod 16)\8.
- A&B: `(0,16),(0,17),(0,18),(0,19),(0,4)…(0,7),(1,8)…(1,15)`, repeated. INFERRED: on the A&B LA hardware, logic channels 0–3 come from bits 16–19 of the sample word, a wiring/packing hint for the LA data format.

### 6.2 `statedis` – state-listing symbol table (B 1584–28209; A&B 2740–37557)
- Line 1584 `statedis` is followed by `False` (state display off). Then come **exactly 1024 records**.
- Each record (CONFIRMED): `pattern string` (16 chars in B, 24 in A&B, using X/0/1, MSB first), `label string`, W numbers (one per bit, bit 0 first: 48='0', 49='1', 0 = X in a defined entry, 255 = unused entry), 8 numbers = ASCII codes of an upper-case 8-char name padded with 32.
- Records are 26 lines (B: 2+16+8) or 34 lines (A&B: 2+24+8). 1024 × 26 = 26624 lines; 1024 × 34 = 34816.
- Content is identical in all files. Records 0, 4, 8 are defined: `XXXXXXXXXXXXXXX0` "/read", `…X0X` "/WRITE", `…1XX` "RESET".
- The 8-char name column is a *separate, compacted* list that shares the row index: rows 0, 1, 2 = "/READ", "/WRITE", "RESET".
- Value histogram for B: 255 ×16336, 0 ×45, 48 ×2, 49 ×1. In A&B: 255 ×24504, 0 ×69, 48 ×2, 49 ×1.
- INFERRED: a logic-analyzer "state listing" decoder that shows a mnemonic when the bus matches a pattern. A demo table.

### 6.3 `searchgroup` (B 28210–28223; A&B 37558–37571)
CONFIRMED raw content: `searchgroup`, `XXXXXXXXXXXXXXXX` (32 X in A&B), `8`, `XX`, `''`, `9`, `XX`, `''`, `10`, `XX`, `''`, `11`, `XX`, `0`.
INFERRED: a search pattern plus 4 (group code, 2-char value, text) entries for the "Search D15-D0 / D7-D0 data" function. That function exists in the exe strings.

### 6.4 Signal names + display-row table (B 28224–33184; A&B 37572–42532)
- 160 name lines: `Chan D 0..159` (B) or `Chan LA 0..159` (A&B). CONFIRMED.
- Then **4801 integers** (B 28384–33184; A&B 37732–42532), with min 0, max 185 (B) or 183 (A&B). 4801 = 1 + 160×10×3, consistent with a VB array `(0 To 4800)`.
- Element 0 = 0. The rest splits cleanly into 1600 triplets `(source code, 0, kind)`, and each consecutive group of 10 triplets is identical. So it is 160 rows × 10 copies.
- B rows: 0–3 = `(0..3, 0, 2)`, i.e. bus groups Hexdecimal/Decimal/ASCII/Binary, kind 2 = bus. Rows 4–159 = `(30..185, 0, 0)`, i.e. single logic bit, code = 30 + n.
- A&B rows: 0–3 = `(16..19,0,2)`, 4–5 = `(4,0,2)`, `(5,0,2)` (USER0/USER1), 6–159 = `(30..183,0,0)`.
- These rows correspond one-to-one to the Ch_D name lists (B: 4 buses + Chan D 0..; A&B: 4 buses + USER0/1 + Chan LA 0..).
- The table is identical in every file of a family. Full dumps: `reports/app/ini/disptable_*.txt`.
- INFERRED: the order and type of rows in the logic/timing view. The 10 copies are probably 10 saved display pages or "objects"; the 10× repetition also shows up in the 6.1 bit map.

### 6.5 A&B-only logic-analyzer/trigger tail (42535–89751)
CONFIRMED structure:
- `trigseq` ×512: sequence-trigger step enables. Element 0 = 1, the rest 0.
- `trigword` header, then **512 trigger-step records of 86 lines**. Each record holds 32× `Trigger word0` (8-char patterns), 5× `Trigger value` (=110, the same pixel level as B's TrigWdA default), and source 0, number 1, mode 0, edge 0, if 0, rate 5.
- Serial-trigger settings, including 522 (`trigserialtext`, `trigserialbit`) pairs.
- `trigpulseno`=100.
- 20 `pPodMode` values (one per pod?).
- `bnc`, `trigboardsource`, `trigserialtype`, `trigserialorder`, `trigla_scope`.
- INFERRED: settings for the la2132/la2232 logic analyzer (the module `la2232dll.dll` exists).

### 6.6 What is *not* there
- No saved waveform samples: there are no runs of 1024, 650 or 32768 8-bit values with signal-like statistics.
- No display buffer.
- No per-range or per-channel calibration tables: nothing with one small integer per V/div range per channel, and no 12-bit 0–4095 DAC values. A scan of all six files finds values outside 0..255 only in colours (`User color`, `Scolor`), window geometry, cursor and screen positions, `CursorT delay`, and `Rate0..4` = -1. The only calibration-like key is `Adjaddr` (206 in one file).
- Every large block is a logic-analyzer UI table (state symbols, display rows, trigger sequences) whose size is fixed by array dimensions.
- Analog calibration, if it exists, must live elsewhere: in the DLL, in EEPROM on the device, or in another file.

## 7. Check of the known Module1.bas meanings against the files

| variable | brief | observed | verdict |
|---|---|---|---|
| Cp_val | 0 AC, 1 DC, 2 GND | 1 | consistent (DC) |
| P_attn | 0 1:1 … 3 1000:1 | 1 | consistent (10:1) |
| Div | 0=10mV..7=2V, before probe | 3 | 100 mV |
| S_val | 0=10mV … 6=1V | B 6, A&B 7 | B: Div 3 × 10 = 1 V = 6, **CONFIRMED consistent**. A&B is off by one step (different table, INFERRED) |
| VOffDex | 3..252, 128 centre | 128 | consistent |
| TrigCh | 0–7 analog, 36–39 logic | 0 | consistent. The TrigSlop key names list exactly ACH0..7 and chlogic..chlogic3 |
| TrigSlop | 0 rising | 0 | consistent |
| TrigWdNA/B | level pixel 3..252 / mask | 110 / 0 (B), 0/0 (A&B) | B consistent. A&B 0 = unset (outside 3..253) |
| v_tshd | (60 − v)·0.05 V | 30 (B) → 1.5 V; 79 (A&B) → −0.95 V | formula CONFIRMED in `set_threshold`. B plausible; A&B probably a different scale |
| Rate | ClkRate code | 8 | 8 = 400 MSa/s by the enum, but see the setrate offset caveat |
| MemMode/Depth | 6=1k,7=8k,8=128k,9=256k | 7 / 9 | consistent; ABuflen = Depth−6 |
| Adjaddr | trigger-position calibration | 0 / 206 | plausible |
| Capture | 0 once, 1 repeat, 2 auto | 2 | **CONFIRMED** (enum capturemode) |
| Zoom | – | 5 | 5 = zoom1_1 (CONFIRMED enum) |

## 8. Notes for anyone writing a reader
- Parse by **position**, not by key name. Key names repeat (4 object blocks, `(ii)` keys, `munTiming`×4, `thickness`×3) and bulk blocks have no keys at all.
- The table sizes are fixed per app:
  - B: 4 channels, Ch_D = 20, state width 16, 1024 symbol records, 160 names, 4801 display values, 99 spares.
  - A&B: 8 channels, Ch_D = 160, state width 24, searchgroup 32, plus the 512-step trigger tail.
- If an older or newer A&B build reads a file with a different spare/new-key count, it only affects the tail, after `trigboardsource`.

## 9. Helper files (reports/app/ini/)
- `compress.py <ini>` → `compressed_*.txt`: whole-file view with numeric runs collapsed.
- `settings.py MAIN [OTHER…]` → `settings_B.tsv`, `settings_AB.tsv`: every settings key/value line (1..`state`) with line number, occurrence count, and value in each family file.
- `keytable.py` → `keytable.md` (the table in section 3).
- `keyruns.py <ini> [start]`: summary of runs of key/value pairs.
- `statetable.py <ini>` → `statetable_all.txt`: decoded 1024-record symbol tables and the searchgroup section.
- `disptable.py <ini> <line>` → `disptable_B_Dso29xx.txt`, `disptable_AB_Dso59xx.txt`: the 4801-value display table as 160×10 triplets. Identical across files in each family (md5 checked).
- `trigtable.py <ini>` → `trigtable_AB.txt`: A&B trigseq and the 512 trigger records.
