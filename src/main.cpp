#include "CLIArgs.hpp"
#include "DataManager.hpp"

#include <fmt/base.h>


int main(int argc, char** argv) {
	slic::ArgParser<CLIArgs> parser{ argc, argv };

	auto res = parser.parse();
	CLIArgs& args = parser.result();
	DataManager::get()->setArgs(args);
	if (args.help) {
		parser.printHelp();
		return 0;
	}

	if (!res) {
		res.print();
		parser.printHelp();
		return 1;
	}

	// do stuff

	return 0;
}