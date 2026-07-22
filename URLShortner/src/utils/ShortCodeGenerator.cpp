#include "utils/ShortCodeGenerator.h"

#include <random>

std::string ShortCodeGenerator::generate(int length)
{
	const std::string characters =
		"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
		"abcdefghijklmnopqrstuvwxyz"
		"0123456789";

	std::random_device randomDevice;

	std::mt19937 generator(randomDevice());

	std::uniform_int_distribution<> distribution(
		0,
		characters.size() - 1
	);

	std::string code;
	for (int i = 0; i < length; i++) {
		code += characters[distribution(generator)];
	}
	return code;
}