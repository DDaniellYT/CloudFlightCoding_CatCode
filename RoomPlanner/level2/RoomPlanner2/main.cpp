#include <iostream>
#include <fstream>
#include <string>

typedef struct room {
    int x;
    int y;
    int desks;
}Room;


void printRooms(Room* rooms, int size) {
    for (int i = 0; i < size; i++) {
        std::cout << "Room number " << i << " : x = " << rooms[i].x << ", y = " << rooms[i].y << ", desks = " << rooms[i].desks << std::endl;
    }
}
void writeResults(std::ofstream& res, Room* rooms, int size) {
    for(int j = 0; j < size; j++){
        for (int i = 1; i <= rooms[j].desks; i++) {
            res << i << " " << i << " " << i << " ";
            if (i % (rooms[j].x/3) == 0)
                res << std::endl;
        }
        res << std::endl;
    }
}

void processProblem_1(int level) {

    std::ifstream file("../level2_" + std::to_string(level) + ".in");

    if (!file) {
        std::cerr << "File not found!" << std::endl;
    }
    else {
        int number;
        file >> number;
        Room* rooms = (Room*)malloc(sizeof(Room) * number);
        int i = 0;
        while (file >> rooms[i].x) {
            file >> rooms[i].y;
            file >> rooms[i].desks;
            i++;
        }
        printRooms(rooms, i);

        std::ofstream res("../level2_" + std::to_string(level) + "_res.out");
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