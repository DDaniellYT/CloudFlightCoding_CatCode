#include <iostream>
#include <fstream>
#include <string>

typedef struct room {
    int x;
    int y;
}Room;


void printRooms(Room* rooms, int size) {
    for (int i = 0; i < size; i++) {
        std::cout << "Room number " << i << " : x = " << rooms[i].x << ", y = " << rooms[i].y << std::endl;
    }
}
void writeResults(std::ofstream &res, Room* rooms, int size) {
    for (int i = 0; i < size; i++) {
        res << rooms[i].x * rooms[i].y / 3 << std::endl;
    }
}

void processProblem_1(int level) {

    std::ifstream file("../level1_" + std::to_string(level) + ".in");

    if (!file) {
        std::cerr << "File not found!" << std::endl;
    }
    else {
        int number;
        file >> number;
        Room* rooms = (Room*)malloc(sizeof(Room) * number);
        int i = 0;
        while (file >> number) {
            rooms[i].x = number;
            file >> number;
            rooms[i].y = number;
            i++;
        }
        printRooms(rooms, i);

        std::ofstream res("../level1_" + std::to_string(level) + "_res.out");
        writeResults(res, rooms, i);
        res.close();
    }
    file.close();
    
}

int main() {

    for (int i = 1; i <= 5; i++)
        processProblem_1(i);

    return 0;
}