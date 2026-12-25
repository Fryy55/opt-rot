#include "CLIArgs.hpp"
#include "DataManager.hpp"
#include "parse.hpp"
#include "printError.hpp"
#include "bestOrient.hpp"
#include "write.hpp"

#include <fmt/chrono.h>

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

	args.output = args.outputSV;

	auto clamp = [](std::uint8_t& x, std::uint8_t max) constexpr static noexcept {
		x = max < x ? max : x;
	};

	clamp(args.maxOverhangAngle, 90u);
	clamp(args.contactTolerance, 100u);
	clamp(args.supportsWeight, 100u);
	clamp(args.heightWeight, 100u);
	clamp(args.contactWeight, 100u);

	if ((args.supportsWeight | args.heightWeight | args.contactWeight) == 0u)
		args.supportsWeight = args.heightWeight = args.contactWeight = 1u;

	std::uint_fast16_t denom = args.supportsWeight + args.heightWeight + args.contactWeight;
	OrientConfig config{
		.overhangAngleDeg=static_cast<float>(args.maxOverhangAngle),
		.contactTolerance=(static_cast<float>(args.contactTolerance) / 100.f),
		.weightSupports=((static_cast<float>(args.supportsWeight)) / denom),
		.weightHeight=((static_cast<float>(args.heightWeight)) / denom),
		.weightContact=((static_cast<float>(args.contactWeight)) / denom)
	};

	fmt::println(
		"Working with the following config:\n"
		"  - Maximum angle:     {:.1f} deg\n"
		"  - Contact tolerance: {:.2f} mm\n"
		"  - Supports weight:   {:.2f} (normalized)\n"
		"  - Height weight:     {:.2f} (normalized)\n"
		"  - Contact weight:    {:.2f} (normalized)\n",
		config.overhangAngleDeg,
		config.contactTolerance,
		config.weightSupports,
		config.weightHeight,
		config.weightContact
	);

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
		dm->getFormat() = DataManager::Format::STL;
	else if (ext == ".3mf")
		dm->getFormat() = DataManager::Format::tMF;
	else if (ext == ".obj")
		dm->getFormat() = DataManager::Format::OBJ;
	else
		printError("input file should specify a valid format in its extension (.stl/.3mf/.obj)");

	auto u8OutStr = outputPath.u8string();
	dm->getOutputString() = { reinterpret_cast<char*>(u8OutStr.data()), std::size(u8OutStr) };


	namespace ch = std::chrono;
	auto start = ch::steady_clock::now();

	auto best = bestOrient(config);
	dm->getResRotMtx() = Eigen::Quaternionf::FromTwoVectors(best.upVector, Eigen::Vector3f::UnitZ()).toRotationMatrix();

	if (args.benchmark) {
		fmt::println(
			"Spent on work: {}",
			ch::duration_cast<ch::milliseconds>(ch::steady_clock::now() - start)
		);
	}

	fmt::println(
		"Optimal orientation (score: {:.3f}, lower is better):\n"
		"  - Projected overhang: {:.2f} mm^2\n"
		"  - Height:             {:.2f} cm\n"
		"  - Contact area:       {:.2f} mm^2",
		best.finalScore,
		best.rawOverhangArea,
		best.rawHeight / 10.f,
		best.rawContactArea
	);

	write();

	return 0;
}