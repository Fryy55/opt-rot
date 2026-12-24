#pragma once

#include <slic.hpp>


struct CLIArgs final {
	std::optional<std::string> output;
	std::optional<std::string_view> outputSV;
	std::string_view input;

	std::uint8_t supportsWeight = 50u;
	std::uint8_t heightWeight = 25u;
	std::uint8_t contactWeight = 25u;
	std::uint8_t maxOverhangAngle = 45u;
	std::uint8_t contactTolerance = 5u;
	bool help = false;
	bool overwrite = false;
	bool benchmark = false;

	static constexpr std::string_view Description{ "Optimal rotation for STL/3MF/OBJ models" };
	static constexpr std::tuple Options{
		slic::Option{ "--help", "-h", &CLIArgs::help, "Show help" },
		slic::Option{ "--overwrite", "-o", &CLIArgs::overwrite, "Overwrites the input file with the rotated one; only takes effect if [OUTPUT] is omitted" },
		slic::Option{ "--supports-weight", "-sw", &CLIArgs::supportsWeight, "Priority of minimizing needed supports during best orientation grading (0-100; higher = more priority, default 50)" },
		slic::Option{ "--height-weight", "-hw", &CLIArgs::heightWeight, "Priority of minimizing height during best orientation grading (0-100; higher = more priority, default 25)" },
		slic::Option{ "--contact-weight", "-cw", &CLIArgs::contactWeight, "Priority of maximizing contact area during best orientation grading (0-100; higher = more priority, default 25)" },
		slic::Option{ "--max-overhang-angle", "-a", &CLIArgs::maxOverhangAngle, "Maximum allowed self-supporting overhang angle in degrees, measured from +Z axis (0-90; default 45)" },
		slic::Option{ "--contact-tolerance", "-c", &CLIArgs::contactTolerance, "Contact tolerance for what's considered to be touching the printing bed in mm/100 (0-100; default 5)" },
		slic::Option{ "--benchmark", "-b", &CLIArgs::benchmark, "Print times spent on raw adjustment calculations" },
		slic::Arg{ "INPUT", &CLIArgs::input, "Input file path" },
		slic::Arg{ "OUTPUT", &CLIArgs::outputSV, "Output file path; writes to `rot-origfilename.ext` if omitted and no `--overwrite` option is present" }
	};
};