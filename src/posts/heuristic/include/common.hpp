#pragma once

#include <cerrno>
#include <expected>
#include <filesystem>
#include <format>
#include <fstream>
#include <string>
#include <vector>
#include <cstdio>
#include <print>
#include <system_error>
#include <utility>

// type aliases
template <typename T>
using vec = std::vector<T>;

using str = std::string;

// file-related types and functions
struct FileError {
	enum class Kind { NotFound, NotAFile, OpenFailed } kind;
	str path;
	std::error_code ec{};

	str err_to_str() const {
		switch (kind) {
			case Kind::NotFound:   return std::format("{}: not found", path);
			case Kind::NotAFile:   return std::format("{}: not a regular file", path);
			case Kind::OpenFailed: return std::format("{}: open failed ({})", path, ec.message());
		}
		std::unreachable();
	}
};

using OpenResult = std::expected<std::ifstream, FileError>;

inline OpenResult open_file(const str& path) {
	std::error_code ec;
	auto st = std::filesystem::status(path, ec);

	if (st.type() == std::filesystem::file_type::not_found)
		return std::unexpected(FileError{FileError::Kind::NotFound, path});
	if (ec)
		return std::unexpected(FileError{FileError::Kind::OpenFailed, path, ec});
	if (!std::filesystem::is_regular_file(st))
		return std::unexpected(FileError{FileError::Kind::NotAFile, path});

	std::ifstream file(path);
	if (!file)
		return std::unexpected(FileError{FileError::Kind::OpenFailed, path,
			std::error_code(errno, std::generic_category())});

	return file;
}
