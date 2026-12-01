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
	std::unordered_map<int, int> idCounts;

	for (int i = 0; i < lines.size(); i++) {
		int id = std::stoi(lines[i]);
		idCounts[id]++;
	}

	std::vector<std::pair<int, int>> idCountsSorted;
	for (auto idCount : idCounts) {
		idCountsSorted.push_back(idCount);
	}
	std::sort(idCountsSorted.begin(), idCountsSorted.end(),
		[](std::pair<int, int> a, std::pair<int, int> b) {
			return a.second > b.second;
		});

	long long result = idCountsSorted[0].first * idCountsSorted[1].first * idCountsSorted[2].first;

	std::cout << "Part 1: " << result << "\n";
	Utils::copy(result);

	// Part 2

	result = 1;
	for (int i = idCountsSorted.size() - 1; i > idCountsSorted.size() - 4; i--) {
		result *= idCountsSorted[i].first;
	}

	std::cout << "Part 2: " << result << "\n";
	Utils::copy(result);
}

int main() {
	std::cout << "Test data results:\n";
	solution("Test.txt");
	std::cout << "Puzzle input results:\n";
	solution("Input.txt");
}