#pragma once
#include <Arduino.h>
#include <OneWire.h>
#include <stdint.h>

namespace ds18 {

enum class Resolution : uint8_t {
    Bits9  = 0x1F,
    Bits10 = 0x3F,
    Bits11 = 0x5F,
    Bits12 = 0x7F
};

enum class Status : uint8_t {
    Ok,
    BusResetFailed,
    CrcMismatch,
    NotReady,
    Disconnected
};

struct Reading {
    Status status = Status::Disconnected;
    int16_t raw = 0; // 1/16 °C units when Status::Ok
    float celsius() const { return static_cast<float>(raw) * 0.0625f; }
};

class Sensor {
public:
    Sensor(OneWire& bus, const uint8_t rom[8]) : bus_(bus) {
        for (uint8_t i = 0; i < 8; ++i) rom_[i] = rom[i];
    }

    Status beginConversion() {
        if (!bus_.reset()) return Status::BusResetFailed;
        bus_.select(rom_);
        bus_.write(0x44, 1); // Convert T (keep parasite power active if used)
        return Status::Ok;
    }

    Reading readTemperature() {
        uint8_t sp[9] = {0};
        if (!bus_.reset()) return {Status::BusResetFailed, 0};
        bus_.select(rom_);
        bus_.write(0xBE); // Read Scratchpad
        for (uint8_t i = 0; i < 9; ++i) sp[i] = bus_.read();

        if (OneWire::crc8(sp, 8) != sp[8]) return {Status::CrcMismatch, 0};
        int16_t raw = static_cast<int16_t>((static_cast<uint16_t>(sp[1]) << 8) | sp[0]);
        if (raw == 0x0550 && sp[4] == 0x7F) {
            // Optional check for power-on reset value if needed
        }
        return {Status::Ok, raw};
    }

private:
    OneWire& bus_;
    uint8_t rom_[8]{};
};

} // namespace ds18
