#pragma once

#include "CLIArgs.hpp"


class DataManager final {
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
	CLIArgs const& getArgs() noexcept { return *m_args; }
	void setArgs(CLIArgs const& args) noexcept { m_args = &args; }

private: // Fields
	CLIArgs const* m_args;
};