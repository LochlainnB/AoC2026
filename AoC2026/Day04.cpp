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

int getMinInstructions(std::string barcode) {
	for (int numInstructions = 1; numInstructions <= barcode.size(); numInstructions++) {
		std::string instructions(numInstructions, '?');
		bool valid = true;
		for (int i = 0; i < barcode.size(); i++) {
			char& curInstruction = instructions[i % numInstructions];
			if (curInstruction == '?') {
				// Unset, ok to write
				curInstruction = barcode[i];
			}
			else if (curInstruction != barcode[i] && barcode[i] != '?') {
				// Mismatch, invalid num instructions
				valid = false;
			}
		}

		if (valid) {
			return numInstructions;
		}
	}
}

void solution(std::string file) {
	std::string rawInput = Utils::loadFile(file);
	// Use lines for 1D vector
	std::vector<std::string> barcodes = Utils::split(rawInput, "\n");

	// Part 1
	int totalInstructions = 0;

	for (std::string barcode : barcodes) {
		totalInstructions += getMinInstructions(barcode);
	}

	std::cout << "Part 1: " << totalInstructions << "\n";
	Utils::copy(totalInstructions);

	// Part 2
	std::string megaBarcode = "";
	for (std::string barcode : barcodes) {
		megaBarcode += barcode;
	}

	totalInstructions = getMinInstructions(megaBarcode);

	std::cout << "Part 2: " << totalInstructions << "\n";
	Utils::copy(totalInstructions);
}

int main() {
	std::cout << "Test data results:\n";
	solution("Test.txt");
	std::cout << "Puzzle input results:\n";
	solution("Input.txt");
}