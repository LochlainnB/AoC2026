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

	// Part 1
	int squares = 0;

	for (int y = 0; y < lines.size(); y++) {
		for (int x = 0; x < lines[y].size(); x++) {
			if (lines[y][x] == '#') {
				for (int offset = 1; y + offset < lines.size() && x + offset < lines[y].size(); offset++) {
					if (lines[y + offset][x] == '#' && lines[y][x + offset] == '#' && lines[y + offset][x + offset] == '#') {
						squares++;
					}
				}
			}
		}
	}

	std::cout << "Part 1: " << squares << "\n";
	Utils::copy(squares);

	// Part 2
	squares = 0;

	for (int y = 0; y < lines.size(); y++) {
		for (int x = 0; x < lines[y].size(); x++) {
			if (lines[y][x] == '#') {
				for (int offset = 1; y + offset < lines.size(); offset++) {
					for (int yComp = 0; yComp < offset; yComp++) {
						int xComp = offset - yComp;
						if (x - yComp < 0 || x + xComp > lines[y].size()) continue;
						if (lines[y + xComp][x - yComp] == '#' && lines[y + yComp][x + xComp] == '#' && lines[y + offset][x + xComp - yComp] == '#') {
							squares++;
						}
					}
				}
			}
		}
	}

	std::cout << "Part 2: " << squares << "\n";
	Utils::copy(squares);
}

int main() {
	std::cout << "Test data results:\n";
	solution("Test.txt");
	std::cout << "Puzzle input results:\n";
	solution("Input.txt");
}