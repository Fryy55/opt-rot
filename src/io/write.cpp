#include "write.hpp"

#include "DataManager.hpp"
#include "printError.hpp"

#include <fmt/color.h>
#include <fmt/os.h>
#include <lib3mf_implicit.hpp>

#include <fstream>


static void writeStl(std::span<Eigen::Vector3f> transformed) {
	auto dm = DataManager::get();
	auto const& meshData = dm->getMeshData();

	std::filebuf out{};
	if (!out.open(dm->getOutputString(), std::ios::out | std::ios::binary))
		printError(fmt::format("export failed: failed to open {}", dm->getOutputString()));

	std::array<char, 80z> header{ "Oriented mesh for QIDISlicer" };
	out.sputn(header.data(), 80z);

	auto triCount = static_cast<std::uint32_t>(meshData.triangles.size());
	out.sputn(reinterpret_cast<char const*>(&triCount), sizeof(triCount));

	for (auto& t : meshData.triangles) {
		auto& v0 = transformed[t.indices.x()];
		auto& v1 = transformed[t.indices.y()];
		auto& v2 = transformed[t.indices.z()];

		std::array<float, 12z> buf{
			0.f, 0.f, 0.f,
			v0.x(), v0.y(), v0.z(),
			v1.x(), v1.y(), v1.z(),
			v2.x(), v2.y(), v2.z()
		};
		out.sputn(reinterpret_cast<char const*>(buf.data()), sizeof(buf));

		std::uint16_t attr = 0u;
		out.sputn(reinterpret_cast<char const*>(&attr), sizeof(attr));
	}

	return;
}

static void write3mf(std::span<Eigen::Vector3f> transformed) {
	auto dm = DataManager::get();
	auto const& meshData = dm->getMeshData();

	auto wrapper = Lib3MF::CWrapper::loadLibrary();
	auto model = wrapper->CreateModel();
	auto meshObj = model->AddMeshObject();
	meshObj->SetName("OrientedModel");

	std::vector<Lib3MF::sPosition> positions;
	positions.reserve(transformed.size());
	for (auto& v : transformed)
		positions.push_back({ v.x(), v.y(), v.z() });

	std::vector<Lib3MF::sTriangle> triangles;
	triangles.reserve(meshData.triangles.size());
	for (auto& t : meshData.triangles) {
		triangles.push_back({
			static_cast<Lib3MF_uint32>(t.indices.x()),
			static_cast<Lib3MF_uint32>(t.indices.y()),
			static_cast<Lib3MF_uint32>(t.indices.z())
		});
	}

	meshObj->SetGeometry(positions, triangles);
	model->AddBuildItem(meshObj.get(), wrapper->GetIdentityTransform());

	model->QueryWriter("3mf")->WriteToFile(dm->getOutputString());

	return;
}

static void writeObj(std::span<Eigen::Vector3f> transformed) {
	auto dm = DataManager::get();

	std::unique_ptr<fmt::ostream> out{};
	try {
		out = std::make_unique<fmt::ostream>(fmt::output_file(dm->getOutputString()));
	} catch (std::exception const& e) {
		printError(fmt::format("export failed: {}", e.what()));
	}

	out->print("# Oriented mesh for QIDISlicer\n");

	for (const auto& v : transformed)
		out->print("v {:.6g} {:.6g} {:.6g}\n", v.x(), v.y(), v.z());

	for (auto& tri : dm->getMeshData().triangles) {
		auto& idx = tri.indices;
		out->print("f {} {} {}\n", idx.x() + 1, idx.y() + 1, idx.z() + 1);
	}

	return;
}


void write() {
	auto dm = DataManager::get();
	auto const& meshData = dm->getMeshData();
	auto const& rotMtx = dm->getResRotMtx();

	constexpr float infF = std::numeric_limits<float>::infinity();
	Eigen::Vector3f minPt{ infF, infF, infF };
	Eigen::Vector3f maxPt{ -infF, -infF, -infF };
	std::vector<Eigen::Vector3f> transformed(meshData.vertices.size());

	for (std::size_t i = 0z; i < meshData.vertices.size(); ++i) {
		transformed[i] = rotMtx * meshData.vertices[i];
		minPt = minPt.cwiseMin(transformed[i]);
		maxPt = maxPt.cwiseMax(transformed[i]);
	}

	Eigen::Vector3f offset(
		0.5f * (minPt.x() + maxPt.x()),
		0.5f * (minPt.y() + maxPt.y()),
		minPt.z()
	);

	for (auto& v : transformed)
		v -= offset;

	std::string& outPath = dm->getOutputString();
	auto fmt = dm->getFormat();


	switch (fmt) {
		case DataManager::Format::STL:
			writeStl(transformed);
			break;

		case DataManager::Format::tMF:
			write3mf(transformed);
			break;

		case DataManager::Format::OBJ:
			writeObj(transformed);
			break;

		default:
			printError("unexpected format at file write");
	}

	fmt::println(fmt::fg(fmt::color::lime_green), "Written {}", outPath);
}