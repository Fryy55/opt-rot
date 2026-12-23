#include "printError.hpp"

#include <fmt/color.h>

#include <cstdlib>


void printError(std::string_view error) noexcept {
	fmt::println(
		fmt::fg(fmt::color::crimson) | fmt::emphasis::bold,
		"Error: {}", fmt::styled(error, fmt::fg(fmt::color::pale_violet_red))
	);

	std::exit(1);
}