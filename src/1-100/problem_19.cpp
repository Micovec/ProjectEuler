#include <iostream>
#include <sys/types.h>

#define FIRST_YEAR      1900

ushort getDaysFromNewYear(ushort month) {
    ushort days = 0;
    ushort monthToJuly = month > 7 ? 7 : month;
    ushort monthFromAugust = month > 7 ? month % 7 : 0;

    days += (monthToJuly + 1) / 2 * 31 + monthToJuly / 2 * 30 - (monthToJuly >= 2 ? 2 : 0);
    days += (monthFromAugust + 1) / 2 * 31 + (monthFromAugust) / 2 * 30;

    return days;
}

ushort getDayOfWeek(ushort month, ushort year) {
    uint leapDays = (year - FIRST_YEAR) / 4 - (year % 4 == 0 && month <= 1) ? 1 : 0;

    return ((static_cast<uint>(year) - FIRST_YEAR) * 365 + getDaysFromNewYear(month) + leapDays) % 7;
}

int main() {
    ushort sundaysOnFirst = 0;

    for (ushort year = 1901; year <= 2000; ++year) {
        for (ushort month = 0; month < 12; ++month) {
            ushort dayOfWeek = getDayOfWeek(month, year);

            if (dayOfWeek == 6) {
                ++sundaysOnFirst;

                std::cout << year << ", " << (month + 1) << std::endl;
            }
        }
    }

    std::cout << "Sundays on first of the month during 20th century: " << sundaysOnFirst << std::endl;
    return 0;
}
