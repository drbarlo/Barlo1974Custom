#pragma once

#include <array>
#include <cmath>
#include <algorithm>

/**
 * Dr. Barlo 18/36 TMB Custom v1.0 - Pure Algorithmic White-Box 18W TMB / 30W 5881 / 36W EL34 (All Cathode Biased, Zero Global NFB)
 *
 * Authentic Circuit-Level Architecture (NO static IRs, NO neural weights):
 *   1. Input Patch & V1 Voicing:
 *        - HI / LO (-6 dB) Input
 *        - NORMAL / TMB / JUMPED Channel Patch
 *        - V1: 5751 (mu ~70, tighter headroom & pedal-friendly articulation) / 12AX7 (mu ~100, classic British roar)
 *   2. NORMAL Channel (1966 Model 1974 - Single Inverting Triode = 180 deg):
 *        - V1a -> Audio-Taper Volume (with subtle low-vol air) -> Zero-Choke Passive Tone Cut (1-10)
 *   3. TMB Channel (Classic 18W TMB Plexi - Two Inverting Triodes + Cathode Follower = 0 deg):
 *        - V1b -> Audio-Taper Volume (with 100pF bright bypass) -> V2a Recovery -> DC-Coupled Cathode Follower (V2b)
 *          -> Interactive Marshall FMV 3-Band Tone Stack (Bass / Middle / Treble) with zero gain choke.
 *   4. Differential Long-Tailed Pair (LTP) Phase Inverter (V3 - Zero Global NFB):
 *        - TMB (0 deg) drives Grid 1; NORMAL (180 deg) drives Grid 2!
 *        - Differential sum: Vdiff = Grid1 - Grid2 = (+TMB) - (-Normal) = +(TMB + Normal) -> 100% IN-PHASE JUMPED!
 *        - Authentic Marshall 82k/100k slight plate imbalance + tail current limiting.
 *   5. 3-Mode Cathode-Biased Push-Pull Power Stage & Output Transformer:
 *        - 18W EL84: 2x EL84 (cathode bias) + Radiospares/Drake 18W OT + EZ81 Tube Rectifier (or SS)
 *        - 30W 5881: 2x 5881 (cathode bias) + ClassicTone Plexi OT     + GZ34 Tube Rectifier (or SS)
 *        - 36W EL34: 2x EL34 (cathode bias) + ClassicTone Plexi OT     + GZ34 Tube Rectifier (or SS)
 *   6. Studio EQ Bay:
 *        - Independent PRE / POST / OFF 7-Band ZDF Gyrator GE-7 + 666 Hz Complementary Butterworth Split Shelf.
 */

class M1836OnePoleF
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processLP (float x, float fc, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (std::max (fc, 10.0f), fs * 0.45f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float y = v + z;
        z = y + v;
        return y;
    }

    inline float processHP (float x, float fc, float fs) noexcept
    {
        return x - processLP (x, fc, fs);
    }

private:
    float z = 0.0f;
};

class M1836ShelfF
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processHighShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (std::max (fc / sqG, 20.0f), fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return lp + G * (x - lp);
    }

    inline float processLowShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (std::max (fc * sqG, 20.0f), fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return G * lp + (x - lp);
    }

private:
    float z = 0.0f;
};

class M1836PeakF
{
public:
    void reset() noexcept { ic1 = 0.0f; ic2 = 0.0f; }

    inline float processPeak (float x, float fc, float Q, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (std::max (fc, 25.0f), fs * 0.45f);
        const float A = std::pow (10.0f, gainDb * 0.025f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float k = 1.0f / (std::max (Q, 0.25f) * A);
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1;
        const float a3 = g * a2;
        const float v3 = x - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        return x + k * (A * A - 1.0f) * v1;
    }

private:
    float ic1 = 0.0f;
    float ic2 = 0.0f;
};

namespace M1836Math
{
static inline float triodeSat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / cPos);

    const float un = u / cNeg;
    return cNeg * (un / std::sqrt (1.0f + un * un));
}

// EL84 pentode: singing, harmonically dense early compression with sweet British grind
static inline float el84Sat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 0.96f));

    const float un = u / cNeg;
    return cNeg * (un / std::sqrt (1.0f + 0.88f * un * un));
}

// 5881 beam tetrode: bigger headroom, round creamy mids, muscular punch
static inline float p5881Sat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 1.12f));

    const float un = u / (cNeg * 1.08f);
    return (cNeg * 1.08f) * (un / std::sqrt (1.0f + 0.68f * un * un));
}

// EL34 pentode: firm asymmetrical British roar, snarling upper-mids & chewy compression
static inline float el34Sat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 1.02f));

    const float un = u / (cNeg * 1.04f);
    return (cNeg * 1.04f) * (un / std::sqrt (1.0f + 0.78f * un * un));
}
} // namespace M1836Math

class M1836TriodeStage
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        atkCoeff = 1.0f - std::exp (-1.0f / (0.007f * fs));
        relCoeff = 1.0f - std::exp (-1.0f / (0.065f * fs));
        reset();
    }

    void reset() noexcept
    {
        biasEnv = 0.0f;
        dcHp.reset();
        millerLp.reset();
    }

    // Inverting common-cathode triode stage (180 deg phase shift)
    inline float process (float x, float gain, float gridThresh, float hpFc, float lpFc) noexcept
    {
        float xGrid = x;
        float gCur = 0.0f;
        if (x > gridThresh)
        {
            const float over = x - gridThresh;
            xGrid = gridThresh + 0.48f * (over / (1.0f + over / 0.48f));
            gCur = over;
        }

        const float coeff = (gCur > biasEnv) ? atkCoeff : relCoeff;
        biasEnv += coeff * (gCur - biasEnv);
        const float biasShift = 0.22f * std::tanh (biasEnv * 1.10f);

        const float u = (xGrid - biasShift) * gain;
        float y = -M1836Math::triodeSat (u, 1.95f, 2.55f);
        y = dcHp.processHP (y, hpFc, fs);
        y = millerLp.processLP (y, lpFc, fs);
        return y;
    }

private:
    float fs = 88200.0f;
    float atkCoeff = 0.001f;
    float relCoeff = 0.0001f;
    float biasEnv = 0.0f;

    M1836OnePoleF dcHp;
    M1836OnePoleF millerLp;
};

class M1836CathodeFollower
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        atkCoeff = 1.0f - std::exp (-1.0f / (0.006f * fs));
        relCoeff = 1.0f - std::exp (-1.0f / (0.055f * fs));
        reset();
    }

    void reset() noexcept
    {
        cfEnv = 0.0f;
        dcHp.reset();
    }

    // Classic Marshall DC-coupled Cathode Follower (non-inverting, 0 deg):
    // Produces warm asymmetric compression on positive swings and drives the FMV stack with low Z.
    inline float process (float x) noexcept
    {
        float y = x;
        float posOver = 0.0f;
        constexpr float kCfKnee = 0.85f;
        if (x > kCfKnee)
        {
            posOver = x - kCfKnee;
            y = kCfKnee + 0.78f * std::tanh (posOver / 0.78f);
        }
        else if (x < -1.85f)
        {
            const float negOver = -(x + 1.85f);
            y = -1.85f - 1.15f * std::tanh (negOver / 1.15f);
        }

        const float coeff = (posOver > cfEnv) ? atkCoeff : relCoeff;
        cfEnv += coeff * (posOver - cfEnv);
        y -= 0.09f * std::tanh (cfEnv * 0.90f);

        return dcHp.processHP (y * 0.96f, 24.0f, fs);
    }

private:
    float fs = 88200.0f;
    float atkCoeff = 0.001f;
    float relCoeff = 0.0001f;
    float cfEnv = 0.0f;
    M1836OnePoleF dcHp;
};

class M1836FmvToneStack
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        reset();
    }

    void reset() noexcept
    {
        bassShelf.reset();
        midPeak.reset();
        trebleShelf.reset();
        airPeak.reset();
    }

    // Marshall TMB / Plexi FMV 3-Band Tone Stack (0..1 normalized knobs):
    // Zero artificial insertion choke! Centered at 5/5/5 with lively Marshall mid-punch & open top.
    inline float process (float x, float bass01, float mid01, float treb01) noexcept
    {
        const float b = std::clamp (bass01, 0.0f, 1.0f);
        const float m = std::clamp (mid01,  0.0f, 1.0f);
        const float t = std::clamp (treb01, 0.0f, 1.0f);

        // FMV interaction: turning Treble up shifts mid-scoop slightly higher; Middle fills the 550-720 Hz vocal core
        const float bassDb = (b - 0.50f) * 11.5f;
        const float midFc  = 560.0f + t * 170.0f;
        const float midDb  = (m - 0.50f) * 12.5f - (1.0f - m) * 1.8f;
        const float trebDb = (t - 0.50f) * 12.0f;

        float y = bassShelf.processLowShelf (x, 145.0f, bassDb, fs);
        y = midPeak.processPeak (y, midFc, 0.95f, midDb, fs);
        y = trebleShelf.processHighShelf (y, 2100.0f, trebDb, fs);

        // Subtle Marshall cathode-follower / 500pF treble cap brilliance above 3.5 kHz when Treble > 5
        const float airDb = std::max (0.0f, t - 0.45f) * 3.4f;
        y = airPeak.processPeak (y, 3850.0f, 1.05f, airDb, fs);

        // Slight natural tone-stack level interaction (opening knobs increases drive cleanly)
        const float stackDrive = 0.88f + 0.10f * b + 0.14f * m + 0.14f * t;
        return y * stackDrive;
    }

private:
    float fs = 88200.0f;
    M1836ShelfF bassShelf;
    M1836PeakF  midPeak;
    M1836ShelfF trebleShelf;
    M1836PeakF  airPeak;
};

class M1836DifferentialLTP
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        atkCoeff = 1.0f - std::exp (-1.0f / (0.008f * fs));
        relCoeff = 1.0f - std::exp (-1.0f / (0.075f * fs));
        reset();
    }

    void reset() noexcept
    {
        tailEnv = 0.0f;
        hpA.reset();
        hpB.reset();
        lpA.reset();
        lpB.reset();
    }

    // Authentic Zero-NFB Differential Long-Tailed Pair (V3):
    //   grid1 = TMB channel (0 deg), grid2 = NORMAL channel (180 deg)
    //   vDiff = grid1 - grid2 = (+TMB) - (-Normal) = +(TMB + Normal) -> 100% IN-PHASE JUMPED!
    inline void process (float grid1_Tmb, float grid2_Norm, float& outA, float& outB) noexcept
    {
        const float vDiff = grid1_Tmb - grid2_Norm;
        const float vCm   = 0.5f * (grid1_Tmb + grid2_Norm);

        const float absDiff = std::abs (vDiff);
        const float coeff = (absDiff > tailEnv) ? atkCoeff : relCoeff;
        tailEnv += coeff * (absDiff - tailEnv);

        // Tail current dynamic sag/compression + slight common-mode shift when jumped
        const float tailShift = 0.15f * std::tanh (tailEnv * 0.90f) + 0.04f * std::tanh (vCm);

        // Classic Marshall LTP slight plate-load asymmetry (82k vs 100k -> rich even-order bloom)
        const float uA =  (vDiff - tailShift) * 1.48f;
        const float uB = -(vDiff + tailShift * 0.85f) * 1.56f;

        float a = M1836Math::triodeSat (uA, 1.55f, 1.80f);
        float b = M1836Math::triodeSat (uB, 1.62f, 1.72f);

        // Open wide bandwidth (15.5 kHz) -> zero high-end choke!
        a = lpA.processLP (hpA.processHP (a, 34.0f, fs), 15500.0f, fs);
        b = lpB.processLP (hpB.processHP (b, 34.0f, fs), 14800.0f, fs);

        outA = a;
        outB = b;
    }

private:
    float fs = 88200.0f;
    float atkCoeff = 0.001f;
    float relCoeff = 0.0001f;
    float tailEnv = 0.0f;

    M1836OnePoleF hpA, hpB;
    M1836OnePoleF lpA, lpB;
};

class M1836PowerStage
{
public:
    static constexpr int kPowerEL84 = 0; // 18W 2x EL84 + RS/Drake 18W OT + EZ81 (or SS)
    static constexpr int kPower5881 = 1; // 30W 2x 5881 + ClassicTone Plexi OT + GZ34 (or SS)
    static constexpr int kPowerEL34 = 2; // 36W 2x EL34 + ClassicTone Plexi OT + GZ34 (or SS)

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        biasAtk = 1.0f - std::exp (-1.0f / (0.014f * fs));
        biasRel = 1.0f - std::exp (-1.0f / (0.095f * fs));
        reset();
    }

    void reset() noexcept
    {
        sagEnv = 0.0f;
        cathodeBiasEnv = 0.0f;
        lastSagFraction = 0.0f;
        otBassLp.reset();
        otTopLp.reset();
        otVoiceShelf.reset();
        otPresencePeak.reset();
        dcHp.reset();
        spkLp1.reset();
        spkLp2.reset();
    }

    // All three power modes are authentic CATHODE-BIASED push-pull!
    // isSSRect: false = Honest Tube Rectifier (EZ81 for EL84, GZ34 for 5881 & EL34), true = SS Rectifier
    inline float process (float driveA, float driveB, int powerMode, bool isSSRect) noexcept
    {
        const int mode = std::clamp (powerMode, 0, 2);

        float driveScale = 3.85f;
        float kBiasDepth = 0.30f;
        if (mode == kPower5881)      { driveScale = 3.05f; kBiasDepth = 0.24f; }
        else if (mode == kPowerEL34) { driveScale = 3.45f; kBiasDepth = 0.26f; }

        const float uA = driveA * driveScale;
        const float uB = driveB * driveScale;

        // Shared Cathode Resistor Bias Shift (authentic cathode-bias breathing & sweet harmonic bloom)
        const float currentSum = std::max (0.0f, uA) + std::max (0.0f, uB);
        const float bCoeff = (currentSum > cathodeBiasEnv) ? biasAtk : biasRel;
        cathodeBiasEnv += bCoeff * (currentSum - cathodeBiasEnv);
        const float kBias = kBiasDepth * std::tanh (cathodeBiasEnv * 0.72f);

        // Honest Rectifier Sag Physics:
        //   EL84 + TUBE -> EZ81 (elastic 18W sag)
        //   5881/EL34 + TUBE -> GZ34 (punchy high-current tube sag; never fake EZ81)
        //   ANY + SS -> Silicon Solid-State (stiff rail)
        float sagAtkMs = 13.0f;
        float sagRelMs = 95.0f;
        float sagDepth = 0.115f; // EZ81
        if (isSSRect)
        {
            sagAtkMs = 8.0f;
            sagRelMs = 48.0f;
            sagDepth = 0.012f;   // SS
        }
        else if (mode != kPowerEL84)
        {
            sagAtkMs = 11.0f;
            sagRelMs = 72.0f;
            sagDepth = 0.068f;   // GZ34
        }

        const float sAtk = 1.0f - std::exp (-1.0f / (sagAtkMs * 0.001f * fs));
        const float sRel = 1.0f - std::exp (-1.0f / (sagRelMs * 0.001f * fs));
        const float curDraw = std::max (0.0f, 0.5f * (std::abs (uA) + std::abs (uB)) - 0.34f);
        sagEnv += ((curDraw > sagEnv) ? sAtk : sRel) * (curDraw - sagEnv);

        const float bPlus = 1.0f / (1.0f + sagDepth * std::min (sagEnv, 3.0f));
        lastSagFraction = 1.0f - bPlus;

        float iA = 0.0f;
        float iB = 0.0f;
        if (mode == kPowerEL84)
        {
            iA = M1836Math::el84Sat  (uA - kBias, 0.88f * bPlus, 1.28f * bPlus);
            iB = M1836Math::el84Sat  (uB - kBias, 0.86f * bPlus, 1.26f * bPlus);
        }
        else if (mode == kPower5881)
        {
            iA = M1836Math::p5881Sat (uA - kBias, 1.08f * bPlus, 1.48f * bPlus);
            iB = M1836Math::p5881Sat (uB - kBias, 1.06f * bPlus, 1.46f * bPlus);
        }
        else
        {
            iA = M1836Math::el34Sat  (uA - kBias, 1.00f * bPlus, 1.40f * bPlus);
            iB = M1836Math::el34Sat  (uB - kBias, 0.98f * bPlus, 1.38f * bPlus);
        }

        // Push-Pull differential primary
        float y = 0.5f * (iA - iB);
        y = dcHp.processHP (y, (mode == kPowerEL84) ? 38.0f : 32.0f, fs);

        // Output Transformer Core Saturation & Open High-End (NO treble choke!)
        //   EL84: Radiospares / Drake 18W OT (155 Hz core, 10.6 kHz open silky top)
        //   5881: ClassicTone Plexi OT (112 Hz tight core, 11.8 kHz open top, warm 320 Hz mid-body)
        //   EL34: ClassicTone Plexi OT (115 Hz tight core, 12.2 kHz open top, 2.4 kHz British snarl)
        float otBassFc   = 155.0f;
        float otCoreCeil = 0.78f;
        float otTopFc    = 10600.0f;
        if (mode == kPower5881)      { otBassFc = 112.0f; otCoreCeil = 1.04f; otTopFc = 11800.0f; }
        else if (mode == kPowerEL34) { otBassFc = 115.0f; otCoreCeil = 0.96f; otTopFc = 12200.0f; }

        const float lowFlux = otBassLp.processLP (y, otBassFc, fs);
        const float highPart = y - lowFlux;
        const float satLow = otCoreCeil * std::tanh (lowFlux / otCoreCeil);
        float yOt = satLow + highPart;

        if (mode == kPowerEL84)
            yOt = otPresencePeak.processPeak (yOt, 1850.0f, 0.85f, 1.2f, fs); // Singing 18W EL84 upper-mid vocal focus
        else if (mode == kPower5881)
            yOt = otVoiceShelf.processLowShelf (yOt, 320.0f, 1.2f, fs);       // Creamy 5881 lower-mid muscle
        else
            yOt = otPresencePeak.processPeak (yOt, 2450.0f, 0.90f, 1.4f, fs); // Classic EL34 British bite

        yOt = otTopLp.processLP (yOt, otTopFc, fs);

        // Subtle electrical speaker-load impedance interaction (~100 Hz, NOT a cab IR)
        const float resLp = spkLp1.processLP (yOt, 128.0f, fs);
        const float resBp = resLp - spkLp2.processLP (resLp, 76.0f, fs);
        const float outTrim = (mode == kPowerEL84) ? 1.06f : ((mode == kPower5881) ? 0.92f : 0.98f);
        return (yOt + 0.13f * resBp) * outTrim;
    }

    inline float getLastSagFraction() const noexcept { return lastSagFraction; }

private:
    float fs = 88200.0f;
    float biasAtk = 0.001f;
    float biasRel = 0.0001f;
    float sagEnv = 0.0f;
    float cathodeBiasEnv = 0.0f;
    float lastSagFraction = 0.0f;

    M1836OnePoleF otBassLp;
    M1836OnePoleF otTopLp;
    M1836ShelfF   otVoiceShelf;
    M1836PeakF    otPresencePeak;
    M1836OnePoleF dcHp;
    M1836OnePoleF spkLp1;
    M1836OnePoleF spkLp2;
};

class M1836AmpChannel
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        v1Norm.prepare (sampleRate);
        v1Tmb.prepare (sampleRate);
        v2aTmb.prepare (sampleRate);
        v2bCF.prepare (sampleRate);
        fmvStack.prepare (sampleRate);
        ltp.prepare (sampleRate);
        power.prepare (sampleRate);
        reset();
    }

    void reset() noexcept
    {
        inHp.reset();
        inLp.reset();
        normBrightHp.reset();
        normToneLp.reset();
        normToneAir.reset();
        tmbBrightHp.reset();
        v1Norm.reset();
        v1Tmb.reset();
        v2aTmb.reset();
        v2bCF.reset();
        fmvStack.reset();
        ltp.reset();
        power.reset();
    }

    // channelMode: 0 = NORMAL, 1 = TMB, 2 = JUMPED (Differential LTP -> 100% in-phase!)
    // isV1_5751:   true = 5751 (mu ~70, crisp headroom), false = 12AX7 (mu ~100, classic roar)
    // powerMode:   0 = 18W EL84, 1 = 30W 5881, 2 = 36W EL34 (all cathode bias)
    // isSSRect:    false = Tube Rect (EZ81 on EL84 / GZ34 on 5881 & EL34), true = SS Rect
    inline float processSample (float input,
                                float normVol01,
                                float normTone01,
                                float tmbVol01,
                                float bass01,
                                float mid01,
                                float treb01,
                                bool isHiInput,
                                int channelMode,
                                bool isV1_5751,
                                int powerMode,
                                bool isSSRect) noexcept
    {
        const float inPad = isHiInput ? 1.0f : 0.50f;
        float x = input * 2.10f * inPad;
        x = inHp.processHP (x, 26.0f, fs);
        x = inLp.processLP (x, isHiInput ? 19500.0f : 14500.0f, fs);

        const float inNorm = (channelMode == 0 || channelMode == 2) ? x : 0.0f;
        const float inTmb  = (channelMode == 1 || channelMode == 2) ? x : 0.0f;

        // V1: 5751 (70% gain, wider grid headroom) vs 12AX7 (full 100% British gain)
        const float v1GainNorm = isV1_5751 ? 2.60f : 3.90f;
        const float v1GainTmb  = isV1_5751 ? 2.30f : 3.65f;
        const float v1GridThr  = isV1_5751 ? 0.82f : 0.60f;

        // =========================================================================
        // A. NORMAL CHANNEL (1966 Model 1974 -> Single Inverting Triode = 180 deg)
        // =========================================================================
        float normToGrid2 = 0.0f;
        {
            const float v1aOut = v1Norm.process (inNorm, v1GainNorm, v1GridThr, 36.0f, 18500.0f);

            // Smooth vintage audio taper with zero dead-zone choke:
            // Vol 1 -> 0.0, Vol 3 -> ~0.16, Vol 5 -> ~0.48, Vol 8 -> ~1.18, Vol 10 -> ~1.72
            const float nTaper = std::pow (std::clamp (normVol01, 0.0f, 1.0f), 1.95f) * 1.72f;
            const float nBright = (1.0f - normVol01) * std::sqrt (std::clamp (normVol01, 0.0f, 1.0f)) * 0.16f;
            float yN = v1aOut * nTaper + nBright * normBrightHp.processHP (v1aOut, 2600.0f, fs);

            // Zero-Choke 18W Normal Passive Tone (1 -> warm 580 Hz, 5 -> 3.0 kHz, 10 -> wide open 16 kHz)
            const float nToneFc = 580.0f * std::pow (28.0f, std::clamp (normTone01, 0.0f, 1.0f));
            yN = normToneLp.processLP (yN, nToneFc, fs);
            const float nAirDb = std::max (0.0f, normTone01 - 0.55f) * 3.6f;
            yN = normToneAir.processHighShelf (yN, 2600.0f, nAirDb, fs);

            normToGrid2 = yN; // 180 deg inverted!
        }

        // =========================================================================
        // B. TMB CHANNEL (18W Plexi -> V1b + V2a + Cathode Follower + FMV = 0 deg)
        // =========================================================================
        float tmbToGrid1 = 0.0f;
        {
            const float v1bOut = v1Tmb.process (inTmb, v1GainTmb, v1GridThr, 44.0f, 18500.0f);

            // Audio taper + classic 100pF Marshall bright cap across upper pot lug
            const float tTaper = std::pow (std::clamp (tmbVol01, 0.0f, 1.0f), 2.15f) * 1.38f;
            const float tBright = (1.0f - tmbVol01) * std::sqrt (std::clamp (tmbVol01, 0.0f, 1.0f)) * 0.24f;
            const float yVol = v1bOut * tTaper + tBright * tmbBrightHp.processHP (v1bOut, 2400.0f, fs);

            // V2a second inverting stage (0 deg total!) -> V2b DC-coupled Cathode Follower
            const float v2aOut = v2aTmb.process (yVol, 2.75f, 0.64f, 48.0f, 16800.0f);
            const float cfOut  = v2bCF.process (v2aOut);

            // Interactive Marshall FMV 3-Band Tone Stack (zero insertion choke!)
            tmbToGrid1 = fmvStack.process (cfOut, bass01, mid01, treb01);
        }

        // In JUMPED mode, keep a slight natural shared-B+ / input-impedance loading (~0.92x)
        if (channelMode == 2)
        {
            tmbToGrid1  *= 0.92f;
            normToGrid2 *= 0.92f;
        }

        // =========================================================================
        // C. DIFFERENTIAL LTP PHASE INVERTER (V3 - Zero Global NFB, 100% In-Phase)
        // =========================================================================
        float piA = 0.0f;
        float piB = 0.0f;
        ltp.process (tmbToGrid1, normToGrid2, piA, piB);

        // =========================================================================
        // D. CATHODE-BIASED PUSH-PULL POWER STAGE + OUTPUT TRANSFORMER
        // =========================================================================
        const float yPwr = power.process (piA, piB, powerMode, isSSRect);
        return yPwr * 0.44f;
    }

    inline float getLastSagFraction() const noexcept { return power.getLastSagFraction(); }

private:
    float fs = 88200.0f;
    M1836OnePoleF inHp;
    M1836OnePoleF inLp;
    M1836OnePoleF normBrightHp;
    M1836OnePoleF normToneLp;
    M1836ShelfF   normToneAir;
    M1836OnePoleF tmbBrightHp;

    M1836TriodeStage     v1Norm;
    M1836TriodeStage     v1Tmb;
    M1836TriodeStage     v2aTmb;
    M1836CathodeFollower v2bCF;
    M1836FmvToneStack    fmvStack;
    M1836DifferentialLTP ltp;
    M1836PowerStage      power;
};

class M1836GyratorGE7Block
{
public:
    static constexpr int kNumBands = 7;
    static constexpr std::array<float, kNumBands> kBandFreqs = {
        100.0f, 200.0f, 400.0f, 800.0f, 1600.0f, 3200.0f, 6400.0f
    };

    void prepare (double sampleRate) noexcept
    {
        fs = std::max (sampleRate, 8000.0);
        constexpr float kPi = 3.14159265358979323846f;
        constexpr float kBaseQ = 2.20f;

        for (int i = 0; i < kNumBands; ++i)
        {
            const float fc = std::min (kBandFreqs[static_cast<size_t> (i)],
                                       static_cast<float> (fs * 0.45));
            const float g = std::tan (kPi * fc / static_cast<float> (fs));
            const float k = 1.0f / kBaseQ;
            const float a1Val = 1.0f / (1.0f + g * (g + k));
            const float a2Val = g * a1Val;
            const float a3Val = g * a2Val;

            kDamp[static_cast<size_t> (i)] = k;
            a1[static_cast<size_t> (i)] = a1Val;
            a2[static_cast<size_t> (i)] = a2Val;
            a3[static_cast<size_t> (i)] = a3Val;
            gInst[static_cast<size_t> (i)] = k * a2Val;
        }
        reset();
    }

    void reset() noexcept
    {
        ic1Pos.fill (0.0f);
        ic2Pos.fill (0.0f);
        ic1Neg.fill (0.0f);
        ic2Neg.fill (0.0f);
    }

    inline float processSample (float x,
                                const std::array<float, kNumBands>& wPos,
                                const std::array<float, kNumBands>& wNeg,
                                float levelGain) noexcept
    {
        float num = x;
        float denom = 1.0f;

        for (int i = 0; i < kNumBands; ++i)
        {
            const auto idx = static_cast<size_t> (i);
            const float wp = wPos[idx];
            const float wn = wNeg[idx];

            if (wp > 1.0e-6f)
            {
                const float sPos = kDamp[idx] * (a1[idx] * ic1Pos[idx] - a2[idx] * ic2Pos[idx]);
                num += wp * (gInst[idx] * x + sPos);
            }

            if (wn > 1.0e-6f)
            {
                const float sNeg = kDamp[idx] * (a1[idx] * ic1Neg[idx] - a2[idx] * ic2Neg[idx]);
                num -= wn * sNeg;
                denom += wn * gInst[idx];
            }
        }

        const float y = num / denom;

        for (int i = 0; i < kNumBands; ++i)
        {
            const auto idx = static_cast<size_t> (i);

            const float v3p = x - ic2Pos[idx];
            const float v1p = a1[idx] * ic1Pos[idx] + a2[idx] * v3p;
            const float v2p = ic2Pos[idx] + a2[idx] * ic1Pos[idx] + a3[idx] * v3p;
            ic1Pos[idx] = 2.0f * v1p - ic1Pos[idx];
            ic2Pos[idx] = 2.0f * v2p - ic2Pos[idx];

            const float v3n = y - ic2Neg[idx];
            const float v1n = a1[idx] * ic1Neg[idx] + a2[idx] * v3n;
            const float v2n = ic2Neg[idx] + a2[idx] * ic1Neg[idx] + a3[idx] * v3n;
            ic1Neg[idx] = 2.0f * v1n - ic1Neg[idx];
            ic2Neg[idx] = 2.0f * v2n - ic2Neg[idx];
        }

        float out = y * levelGain;
        constexpr float kCeiling = 3.8f;
        return kCeiling * std::tanh (out / kCeiling);
    }

private:
    double fs = 88200.0;
    std::array<float, kNumBands> kDamp {};
    std::array<float, kNumBands> a1 {};
    std::array<float, kNumBands> a2 {};
    std::array<float, kNumBands> a3 {};
    std::array<float, kNumBands> gInst {};
    std::array<float, kNumBands> ic1Pos {};
    std::array<float, kNumBands> ic2Pos {};
    std::array<float, kNumBands> ic1Neg {};
    std::array<float, kNumBands> ic2Neg {};
};

class M1836SplitShelf666Block
{
public:
    static constexpr double kPivotHz = 666.0;

    void prepare (double sampleRate) noexcept
    {
        constexpr double kPi = 3.14159265358979323846;
        const double clampedFs = std::max (sampleRate, 8000.0);
        const double clampedFc = std::min (kPivotHz, clampedFs * 0.45);
        g0 = std::tan (kPi * clampedFc / clampedFs);
        reset();
    }

    void reset() noexcept
    {
        loIc1 = 0.0; loIc2 = 0.0;
        hiIc1 = 0.0; hiIc2 = 0.0;
    }

    inline float processSample (float xIn, float lowDb, float highDb) noexcept
    {
        constexpr double k = 1.4142135623730950488;

        double y = static_cast<double> (xIn);
        {
            const double A = std::pow (10.0, static_cast<double> (lowDb) * 0.025);
            const double g = g0 / std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = y - loIc2;
            const double v1 = a1 * loIc1 + a2 * v3;
            const double v2 = loIc2 + a2 * loIc1 + a3 * v3;
            loIc1 = 2.0 * v1 - loIc1;
            loIc2 = 2.0 * v2 - loIc2;
            y = y + k * (A - 1.0) * v1 + (A * A - 1.0) * v2;
        }
        {
            const double A = std::pow (10.0, static_cast<double> (highDb) * 0.025);
            const double g = g0 * std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = y - hiIc2;
            const double v1 = a1 * hiIc1 + a2 * v3;
            const double v2 = hiIc2 + a2 * hiIc1 + a3 * v3;
            hiIc1 = 2.0 * v1 - hiIc1;
            hiIc2 = 2.0 * v2 - hiIc2;
            y = (A * A) * y + k * (1.0 - A) * A * v1 + (1.0 - A * A) * v2;
        }

        return static_cast<float> (y);
    }

private:
    double g0 = 0.02;
    double loIc1 = 0.0, loIc2 = 0.0;
    double hiIc1 = 0.0, hiIc2 = 0.0;
};

struct M1836ChannelEngine
{
    M1836AmpChannel amp;
    M1836GyratorGE7Block ge7;
    M1836SplitShelf666Block shelf666;

    void prepare (double sampleRate) noexcept
    {
        amp.prepare (sampleRate);
        ge7.prepare (sampleRate);
        shelf666.prepare (sampleRate);
    }

    void reset() noexcept
    {
        amp.reset();
        ge7.reset();
        shelf666.reset();
    }
};
