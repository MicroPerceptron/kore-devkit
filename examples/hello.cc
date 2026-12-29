/* SPDX-License-Identifier: MIT */
#include <kore.h>
#include <kore/sdk.h>
#include <stdio.h>

template<unsigned long Unit>
class Uptime {
    KoreClockReading reading{};

public:
    bool read() {
        return kore_time_uptime(&reading) == KORE_STATUS_OK &&
               reading.error == KORE_CLOCK_ERROR_NONE;
    }

    unsigned long count() const { return reading.nanoseconds / Unit; }
};

#if !__STDC_HOSTED__
extern "C"
#endif
int main(int, char **, char **) {
    Uptime<1000000000UL> seconds;
    if (!seconds.read())
        return 1;
    return printf("Kore SDK " KORE_SDK_VERSION_STRING " C++ uptime %lu s\n",
                  seconds.count()) < 0;
}
