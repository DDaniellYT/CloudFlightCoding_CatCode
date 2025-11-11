#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>

typedef struct {
	int amount;
	std::string who;
}bid;

std::vector<std::string> getEntries(std::string bidsS, int numOfBids);
void printAll(std::vector<std::string> entries);
void printAll(std::vector<bid> bids);

int main() {
	std::unordered_map<std::string, std::vector<int>> people;


	std::string bidsS = "15,urtyp,17,neuli,16,schlurchi,25,tokay,75,horni,35,sue,60,sue,65,gap,70 ";
	int initial = 0;
	int currentBid = 0;
	int lastBid = 0;

	int i = 0;
	int numOfBids = 0;
	while (bidsS[i] != ' ') {
		if (bidsS[i] == ',')numOfBids++;
		i++;
	}
	numOfBids /= 2;
	std::vector<std::string> entries = getEntries(bidsS,numOfBids);
	printAll(entries);
	std::vector<bid> bids;
	initial = stoi(entries[0]);
	entries.erase(entries.begin());

	for (int i = 0; i < bids.size(); i++) {
		people[bids[i].who].push_back(bids[i].amount);
	}

	for (auto& pair : people) {
		std::string key = pair.first;
		std::vector<int>& values = pair.second;

		std::cout << "Key: " << key << " -> Values: ";
		for (int val : values) {
			std::cout << val << " ";
		}
		std::cout << std::endl;
	}

}

void printAll(std::vector<std::string> entries) {
	for (int i = 0; i < entries.size(); i++) {
		std::cout << entries[i]<<" ";
	}
	std::cout << "\n";
}
void printAll(std::vector<bid> bids) {
	for (int i = 0; i < bids.size(); i++) {
		std::cout << bids[i].who << " " << bids[i].amount << "\n";
	}
	std::cout << "\n";
}

std::vector<std::string> getEntries(std::string bidsS,int numOfBids) {
	std::vector<std::string> entries;
	int i = 0;
	while (bidsS[i] != ' ') {
		std::string entry = "";
		while (bidsS[i] != ',' && bidsS[i] != ' ') {
			entry += bidsS[i];
			i++;
		}
		if (bidsS[i] == ',')i++;
		entries.push_back(entry);
	}
	return entries;
}