#include "CLIArgs.hpp"
#include "DataManager.hpp"
#include "parse.hpp"
#include "printError.hpp"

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
	if (!args.output) {
		if (args.overwrite)
			args.output = args.input;
		else
			args.output = inputPath.parent_path()/"rot-"/inputPath.filename();
	}
	if (ext == ".stl")
		dm->getFormatID() = "stlb";
	else if (ext == ".3mf")
		dm->getFormatID() = "3mf";
	else if (ext == ".obj")
		dm->getFormatID() = "obj";
	else
		printError("input file should specify a valid format in its extension (.stl/.3mf/.obj)");

	return 0;
}