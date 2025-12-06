#include "ConsoleIO.h"

#include <iomanip>
#include <iostream>
#include <limits>

namespace console {

void discardLine() {
    if (std::cin.fail()) {
        std::cin.clear();
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int promptMenuSelection(const std::string& title, const std::vector<std::string>& options) {
    while (true) {
        std::cout << "\n" << title << "\n";
        for (std::size_t index = 0; index < options.size(); ++index) {
            std::cout << (index + 1) << ". " << options[index] << "\n";
        }
        std::cout << "Bitte Auswahl treffen: ";

        int selection = 0;
        if (std::cin >> selection && selection >= 1 && selection <= static_cast<int>(options.size())) {
            discardLine();
            return selection;
        }

        std::cout << "Ungueltige Auswahl!\n";
        discardLine();
    }
}

double promptPositiveDouble(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        double value = 0.0;
        if (std::cin >> value && value > 0.0) {
            discardLine();
            return value;
        }

        std::cout << "Bitte eine positive Zahl eingeben.\n";
        discardLine();
    }
}

std::uint16_t promptPositiveUint16(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value && value > 0 && value <= std::numeric_limits<std::uint16_t>::max()) {
            discardLine();
            return static_cast<std::uint16_t>(value);
        }

        std::cout << "Bitte eine positive Ganzzahl eingeben.\n";
        discardLine();
    }
}

void printWithPrecision(const std::string& text, double value, const std::string& unit) {
    std::ios::fmtflags previousFlags = std::cout.flags();
    auto previousPrecision = std::cout.precision();

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "\n" << text << ' ' << value;
    if (!unit.empty()) {
        std::cout << ' ' << unit;
    }
    std::cout << ".\n";

    std::cout.flags(previousFlags);
    std::cout.precision(previousPrecision);
}

} // namespace console

