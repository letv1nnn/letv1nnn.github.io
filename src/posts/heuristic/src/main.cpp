#include <common.hpp>

int main(int argc, char **argv) {
	if (argc < 2) {
		std::println(stderr, "ERROR: file path argument is missing in `./build/heuristic [file path]`");	
		return 1;
	}

	auto file = open_file(argv[1]);		
	if (!file) {
		std::println(stderr, "ERROR: {}", file.error().err_to_str());
		return 1;
	}

	std::println(stdout, "INFO: reading from {}...", argv[1]);

	return 0;
}
