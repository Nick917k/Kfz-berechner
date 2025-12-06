#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace console {

void discardLine();
int promptMenuSelection(const std::string& title, const std::vector<std::string>& options);
double promptPositiveDouble(const std::string& prompt);
std::uint16_t promptPositiveUint16(const std::string& prompt);
void printWithPrecision(const std::string& text, double value, const std::string& unit);

} // namespace console

