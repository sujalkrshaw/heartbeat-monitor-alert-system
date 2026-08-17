#include "bpm.h"

BpmEngine::BpmEngine()
    : measuredBpm(0),
      lastBeat(0),
      interval(0)
{
}

void BpmEngine::begin()
{
    lastBeat = millis();

    measuredBpm = 0;

    interval = 0;
}

uint16_t BpmEngine::simulatedBpm(uint16_t adc)
{
    long value = map(
        adc,
        0,
        1023,
        40,
        140
    );

    value = constrain(
        value,
        40,
        140
    );

    return static_cast<uint16_t>(value);
}

bool BpmEngine::update(
    uint32_t now,
    uint16_t targetBpm
)
{
    if (targetBpm == 0)
    {
        return false;
    }

    uint32_t targetInterval =
        60000UL / targetBpm;

    if ((uint32_t)(now - lastBeat) < targetInterval)
    {
        return false;
    }

    interval = now - lastBeat;

    lastBeat = now;

    if (interval == 0)
    {
        return false;
    }

    uint32_t calculatedBpm =
        60000UL / interval;

    calculatedBpm = constrain(
        calculatedBpm,
        40UL,
        140UL
    );

    measuredBpm =
        static_cast<uint16_t>(
            calculatedBpm
        );

    return true;
}

uint16_t BpmEngine::getBpm() const
{
    return measuredBpm;
}

uint32_t BpmEngine::getInterval() const
{
    return interval;
}