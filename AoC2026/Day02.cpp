#pragma once
#include "Utils.h"
#include <algorithm>
#include <iostream>
#include <array>
#include <stack>
#include <map>
#include <unordered_map>
#include <set>
#include <queue>

void solution(std::string file) {
	std::string rawInput = Utils::loadFile(file);
	// Use lines for 1D vector
	std::vector<std::string> lines = Utils::split(rawInput, "\n");
	// Use input for 2D vector
	std::vector<std::vector<std::string>> input;
	for (int i = 0; i < lines.size(); i++) {
		input.push_back(Utils::split(lines[i], " "));
	}

	// Part 1
	std::unordered_map<char, int> colorToOffset = {
		{ 'r', 0 },
		{ 'o', 1 },
		{ 'y', 2 },
		{ 'g', 3 },
		{ 'b', 4 },
		{ 'v', 5 },
	};

	int position = 0;

	for (char instruction : rawInput) {
		int currentOffset = position % 6;
		int targetOffset = colorToOffset[instruction];
		int toMove = targetOffset - currentOffset;
		if (toMove <= 0) toMove += 6;
		position += toMove;
	}

	std::cout << "Part 1: " << position << "\n";
	Utils::copy(position);

	// Part 2
	position = 0;

	std::unordered_map<int, int> remainingInstructions;
	for (char instruction : rawInput) {
		remainingInstructions[colorToOffset[instruction]]++;
	}

	for (int i = 0; i < rawInput.size(); i++) {
		int targetOffset;
		for (int offsetOffset = 0; offsetOffset > -6; offsetOffset--) {
			targetOffset = (position + 6 + offsetOffset) % 6;
			if (remainingInstructions[targetOffset] > 0) {
				remainingInstructions[targetOffset]--;
				offsetOffset = -6;
			}
		}
		int toMove = targetOffset - position % 6;
		if (toMove <= 0) toMove += 6;
		position += toMove;
	}

	std::cout << "Part 2: " << position << "\n";
	Utils::copy(position);
}

int main() {
	std::cout << "Test data results:\n";
	solution("Test.txt");
	std::cout << "Puzzle input results:\n";
	solution("Input.txt");
}