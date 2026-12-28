# Dr. Barlo 18/36 TMB Custom v1.0 (Windows 64-bit VST3)

Kabinsiz (Amp Head - Barlo Reactive 212 v1.1 veya harici IR'lar icin tasarlanmis), sifir global NFB'li, tamamen beyaz-kutu algoritmik **18W TMB / 30W 5881 / 36W EL34 (Tumu Katot Bias)** amfisi + **Diferansiyel LTP ile Tam Ayni Fazda JUMPED** + **V1: 5751 / 12AX7** + bagimsiz **PRE / POST / OFF** yonlendirmeli **7-Bant Gyrator GE-7** ve **666 Hz Cift Butterworth Shelf** VST3 eklentisi.

## Ozellikler
- **3 Kanal Yamasi (`NORMAL / TMB / JUMPED`) + `HI / LO (-6 dB)` Giris:**
  - `NORMAL`: Tek triyotlu safkan 1966 Model 1974 (180 derece) + bogmasiz pasif Tone kontrolu.
  - `TMB`: Iki kazanc kati + Katot Izleyici (Cathode Follower) + Marshall FMV 3-bant EQ (`BASS / MIDDLE / TREBLE`, 0 derece).
  - `JUMPED` (Diferansiyel LTP Girisi): Global NFB olmadigi icin `TMB` (0 derece) LTP'nin 1. izgarasini, `NORMAL` (180 derece) 2. izgarasini surer; iki kanal sifir faz iptaliyle tam ayni fazda toplanir!
- **`V1: 5751 / 12AX7` Anahtari:** `5751` (%70 kazanc, daha yuksek pedal headroom'u ve jilet gibi nota ayrimi) veya `12AX7` (tam Ingiliz hiriltisi).
- **3 Modlu Katot Bias Guc Kati & Cikis Trafosu (PPIMV Yok):**
  - `18W EL84`: 2x EL84 + Radiospares/Drake 18W OT + `EZ81` lambali dogrultucu (veya `SS`).
  - `30W 5881`: 2x 5881 + ClassicTone Plexi OT + `GZ34` lambali dogrultucu (veya `SS`).
  - `36W EL34`: 2x EL34 + ClassicTone Plexi OT + `GZ34` lambali dogrultucu (veya `SS`).
- **Durust Dogrultucu Secimi:** `TUBE` seciliyken EL84'te otomatik `EZ81`, 5881/EL34'te otomatik `GZ34` devreye girer; tek anahtarla `SS` (silikon) moduna gecilebilir + canli `B+ SAG` gostergesi.
- **Studyo Kati:** `OS: 2x / 4x / 8x` + `AUTO 8x MIXDOWN`, `7-Bant Gyrator GE-7 (PRE/POST/OFF)` ve `666 Hz Cift Butterworth Shelf (PRE/POST/OFF)`.
