#include <iostream>
#include <fstream>
#include <string>
#include <vector>

typedef struct room {
    int x;
    int y;
    int desks;
    int deskNumber;
    int count;
}Room;

void printArr(std::vector<std::vector<std::vector<int>>> allLayouts, Room* rooms, int size1);
    
void printRooms(Room* rooms, int size) {
    for (int i = 0; i < size; i++) {
        std::cout << "Room number " << i << " : x = " << rooms[i].x << ", y = " << rooms[i].y << ", desks = " << rooms[i].desks << std::endl;
    }
}
void writeResults(std::ofstream& res, Room* rooms, int size) {
    std::vector<std::vector<std::vector<int>>> allLayouts;

    for (int i = 0; i < size; i++) {
        std::vector<std::vector<int>> layout;
        for (int j = 0; j < rooms[i].y; j++) {
            std::vector<int> row;
            for (int k = 0; k < rooms[i].x; k++) {
                row.push_back(0);
            }
            layout.push_back(row);
        }
        allLayouts.push_back(layout);
    }

    printArr(allLayouts, rooms, 1);

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < rooms[i].y; j++) {
            for (int k = 0; k < rooms[i].x; k++) {
                if (k + 2 >= rooms[i].x && rooms[i].count == 0)break;
                allLayouts[i][j][k] = rooms[i].deskNumber;
                rooms[i].count++;
                if (rooms[i].count == 3) {
                    rooms[i].deskNumber++;
                    rooms[i].count = 0;
                }
            }
        }
    }
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < rooms[i].x; j++) {
            for (int k = 0; k < rooms[i].y; k++) {
                if (k + 2 >= rooms[i].y && rooms[i].count == 0)break;
                if (allLayouts[i][k][j] == 0) {
                    allLayouts[i][k][j] = rooms[i].deskNumber;
                    rooms[i].count++;
                    if (rooms[i].count == 3) {
                        rooms[i].deskNumber++;
                        rooms[i].count = 0;
                    }
                }
            }
        }
    }


    for (int i = 0; i < allLayouts.size(); i++) {
        for (int j = 0; j < rooms[i].y; j++) {
            for (int k = 0; k < rooms[i].x; k++) {
                res << allLayouts[i][j][k] << " ";
            }
            res << "\n";
        }
        res << "\n";
    }
}

void printArr(std::vector<std::vector<std::vector<int>>> allLayouts,Room* rooms, int size1) {
    std::cout << "\n\n\n";
    for (int i = 0; i < size1; i++){
        for (int j = 0; j < rooms[i].y; j++) {
            for (int k = 0; k < rooms[i].x; k++) {
                std::cout << allLayouts[i][j][k] << " ";
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }
}

void processProblem_1(int level) {

    std::string l = std::to_string(level);

    std::ifstream file("../level3_" + l + ".in");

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
            rooms[i].deskNumber = 1;
            rooms[i].count = 0;
            i++;
        }
        printRooms(rooms, i);

        std::ofstream res("../level3_" + l + "_res.out");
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