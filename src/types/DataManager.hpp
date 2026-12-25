#pragma once

#include "CLIArgs.hpp"

#include <Eigen/Dense>


class DataManager final {
public:
	struct MeshData final {
		struct Triangle final {
			Eigen::Vector3i indices;
			Eigen::Vector3f normal;
			float area;
		};

		std::vector<Eigen::Vector3f> vertices{};
		std::vector<Triangle> triangles{};
	};

	enum class Format : std::uint8_t {
		STL,
		tMF,
		OBJ
	};

public:
	static DataManager* get() noexcept {
		static DataManager instance{};

		return &instance;
	}

private:
	DataManager() noexcept = default;

public:
	DataManager(DataManager const&) = delete;
	DataManager& operator=(DataManager const&) = delete;
	DataManager(DataManager&&) = delete;
	DataManager& operator=(DataManager&&) = delete;

private:
	~DataManager() noexcept = default;

public:
	[[nodiscard]] CLIArgs const& getArgs() const noexcept { return *m_args; }
	void setArgs(CLIArgs const& args) noexcept { m_args = &args; }
	[[nodiscard]] MeshData& getMeshData() noexcept { return m_meshData; }
	[[nodiscard]] Format& getFormat() noexcept { return m_format; }
	[[nodiscard]] std::string& getOutputString() noexcept { return m_outputString; }
	[[nodiscard]] Eigen::Matrix3f& getResRotMtx() noexcept { return m_resRotMtx; }

private: // Fields
	MeshData m_meshData;
	std::string m_outputString;
	Eigen::Matrix3f m_resRotMtx;
	CLIArgs const* m_args;
	Format m_format;
};