#pragma once
#include <string>
#include <sstream>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <cctype>
#include <vector>
#include "Stulu/Core/Log.h"

namespace Stulu {
	inline std::string ReadFile(const std::string& path) {
		std::string result;
		std::ifstream inStream(path, std::ios::in | std::ios::binary);

		if (inStream) {
			inStream.seekg(0, std::ios::end);
			result.resize(inStream.tellg());
			inStream.seekg(0, std::ios::beg);
			inStream.read(&result[0], result.size());
			inStream.close();
		}

		return result;
	}
	inline bool FileExists(const char* path) {
		if (FILE* file = fopen(path, "r")) {
			fclose(file);
			return true;
		}
		else {
			return false;
		}
	}
	inline bool FileExists(const std::string& path) {
		return FileExists(path.c_str());
	}

	template<class T>
	inline T& NativeRenderObjectCast(void* obj) {
		return *(T*)obj;
	}
	template<class T>
	inline const T& NativeRenderObjectCast(const void* obj) {
		return *(T*)obj;
	}
	inline std::string CleanPath(std::string& newString) {
		std::transform(newString.begin(), newString.end(), newString.begin(), [](char c) { return c == '\\' ? '/' : c; });
		return newString;
	}
	inline std::string CleanPath(const std::string& string) {
		std::string newString = string;
		std::transform(newString.begin(), newString.end(), newString.begin(), [](char c) { return c == '\\' ? '/' : c; });
		return newString;
	}
	inline std::string UrlDecode(const std::string& urlEncodedString) {
		std::ostringstream output;

		for (size_t i = 0; i < urlEncodedString.length(); i++) {
			// we use 8 bit string, %FF would be the max hex value 
			if (urlEncodedString[i] == '%' && i + 2 < urlEncodedString.length()) {
				std::string hexStr = urlEncodedString.substr(i + 1, 2);
				int value = 0;
				std::istringstream(hexStr) >> std::hex >> value;
				output << static_cast<char>(value);
				i += 2;
			}
			else {
				output << urlEncodedString[i];
			}
		}

		return output.str();
	}

	inline std::vector<std::string> SplitString(const std::string& input, char delimiter = '@') {
		std::vector<std::string> result;
		std::stringstream ss(input);
		std::string item;

		while (std::getline(ss, item, delimiter)) {
			result.push_back(item);
		}

		return result;
	}
	inline bool IsSameFile(const std::filesystem::path& a, const std::filesystem::path& b) {
		std::error_code error;
		return std::filesystem::equivalent(a, b, error);
	}
	// True when path is directory itself or inside of it. Compares without case, like the Windows file system.
	inline bool IsPathInside(const std::filesystem::path& path, const std::filesystem::path& directory) {
		const std::string file = path.generic_string();
		const std::string source = directory.generic_string();

		if (file.size() < source.size() || (file.size() > source.size() && file[source.size()] != '/'))
			return false;

		return std::equal(source.begin(), source.end(), file.begin(), [](unsigned char a, unsigned char b) {
			return std::tolower(a) == std::tolower(b);
		});
	}
	// Replaces the from part of a path inside from with to
	inline std::string RelocatePath(const std::string& path, const std::filesystem::path& from, const std::filesystem::path& to) {
		if (!IsPathInside(path, from))
			return path;
		return to.generic_string() + std::filesystem::path(path).generic_string().substr(from.generic_string().size());
	}
	static const std::string& EmptyString() {
		static std::string str = "";
		return str;
	}
}