#include "CLIArgs.hpp"
#include "DataManager.hpp"
#include "parse.hpp"
#include "printError.hpp"
#include "write.hpp"

#include <filesystem>


int main(int argc, char** argv) {
	auto dm = DataManager::get();
	slic::ArgParser<CLIArgs> parser{ argc, argv };

	auto res = parser.parse();
	CLIArgs& args = parser.result();
	dm->setArgs(args);
	if (args.help) {
		parser.printHelp();
		return 0;
	}

	if (!res) {
		res.print();
		parser.printHelp();
		return 1;
	}

	parse();

	// filename is valid
	namespace fs = std::filesystem;

	fs::path inputPath{ args.input };
	fs::path ext = inputPath.extension();
	fs::path outputPath;
	if (!args.output) {
		if (args.overwrite)
			outputPath = args.input;
		else
			outputPath = inputPath.parent_path()/(u8"rot-" + inputPath.filename().u8string());
	} else {
		outputPath = args.output.value();
	}

	if (ext == ".stl")
		dm->getFormatID() = "stlb";
	else if (ext == ".3mf")
		dm->getFormatID() = "3mf";
	else if (ext == ".obj")
		dm->getFormatID() = "objnomtl";
	else
		printError("input file should specify a valid format in its extension (.stl/.3mf/.obj)");

	auto u8OutStr = outputPath.u8string();
	dm->getOutputString() = { reinterpret_cast<char*>(u8OutStr.data()), std::size(u8OutStr) };

	write();

	return 0;
}