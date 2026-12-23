#pragma once

#include <slic.hpp>


struct CLIArgs final {
	std::string_view input;
	std::optional<std::string_view> output;

	bool help = false;
	bool overwrite = false;

	static constexpr std::string_view Description{ "Optimal rotation for STL/3MF/OBJ models" };
	static constexpr std::tuple Options{
		slic::Option{ "--help", "-h", &CLIArgs::help, "Show help" },
		slic::Option{ "--overwrite", "-o", &CLIArgs::overwrite, "Overwrites the input file with the rotated one; only takes effect if [OUTPUT] is omitted" },
		slic::Arg{ "INPUT", &CLIArgs::input, "Input file path" },
		slic::Arg{ "OUTPUT", &CLIArgs::output, "Output file path; writes to `rot-origfilename.ext` if omitted and no `--overwrite` option is present" }
	};
};