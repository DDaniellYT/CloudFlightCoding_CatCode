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

void printArr(std::vector<std::vector<std::vector<char>>> allLayouts, Room* rooms, int size1);


// the idea is that you keep placing the desks and when you reach an end, if the desk doesnt touch the end
// delete it and place one rotated in its place
// keep going like this and you get the maximum

std::vector<std::vector<std::vector<char>>> placeDesk(std::vector<std::vector<std::vector<char>>> allLayouts, Room* rooms,int rNum, int x, int y, int rotation) {
    int hits = 0;
    char place1 = allLayouts[rNum][y][x];
    char place2;

    allLayouts[rNum][y][x] = 'X';
    if (rotation == 0) {
        place2 = allLayouts[rNum][y + 1][x];
        allLayouts[rNum][y+1][x] = 'X';
    }
    else {
        place2 = allLayouts[rNum][y][x + 1];
        allLayouts[rNum][y][x+1] = 'X';
    }

    std::cout << place1 << " " << place2<<"\n\n";

    for (int i = y-1; (rotation == 0)? i <= y + 2 : i <= y + 1; i++) {
        for (int j = x-1; (rotation == 1)? j <= x + 2 : j <= x + 1; j++) {
            if(rotation == 0)
                if ((i == y || i == y+1) && j == x)continue;
                else {
                    /*try {
                        if (allLayouts.at(rNum).at(i).at(j) != 'X')
                            allLayouts.at(rNum).at(i).at(j) = 'Y';
                    }
                    catch (const std::out_of_range& e) {
                        continue;
                    }*/
                    try {
                        if (allLayouts.at(rNum).at(i).at(j) == '.')continue;
                        else {
                            allLayouts.at(rNum).at(y).at(x) = place1;
                            if (rotation == 0)
                                allLayouts.at(rNum).at(y + 1).at(x) = place2;
                            else
                                allLayouts.at(rNum).at(y).at(x + 1) = place2;
                            return allLayouts;
                        }
                    }
                    catch (const std::out_of_range& e){
                        continue;
                    }
                }
            else {
                if ((j == x || j == x + 1) && i == y)continue;
                else {
                    /*try {
                        if(allLayouts.at(rNum).at(i).at(j) != 'X')
                            allLayouts.at(rNum).at(i).at(j) = 'Y';
                    }
                    catch (const std::out_of_range& e) {
                        continue;
                    }*/
                    try {
                        if (allLayouts.at(rNum).at(i).at(j) == '.')continue;
                        else {
                            allLayouts.at(rNum).at(y).at(x) = place1;
                            if (rotation == 0)
                                allLayouts.at(rNum).at(y + 1).at(x) = place2;
                            else
                                allLayouts.at(rNum).at(y).at(x + 1) = place2;
                            return allLayouts;
                        }
                    }
                    catch (const std::out_of_range& e){
                        continue;
                    }
                }
            }
        }
    }

    return allLayouts;
}

void printRooms(Room* rooms, int size) {
    for (int i = 0; i < size; i++) {
        std::cout << "Room number " << i << " : x = " << rooms[i].x << ", y = " << rooms[i].y << ", desks = " << rooms[i].desks << std::endl;
    }
}
void writeResults(std::ofstream& res, Room* rooms, int size) {
    std::vector<std::vector<std::vector<char>>> allLayouts;

    for (int i = 0; i < size; i++) {
        std::vector<std::vector<char>> layout;
        for (int j = 0; j < rooms[i].y; j++) {
            std::vector<char> row;
            for (int k = 0; k < rooms[i].x; k++) {
                row.push_back('.');
            }
            layout.push_back(row);
        }
        allLayouts.push_back(layout);
    }

    allLayouts = placeDesk(allLayouts, rooms, 0, 0, 0, 1);
    allLayouts = placeDesk(allLayouts, rooms, 0, 0, 2, 1);

    printArr(allLayouts, rooms, size);

    /*for (int i = 0; i < size; i++) {
        for (int j = 0; j < rooms[i].y; j += 2) {
            for (int k = 0; k < rooms[i].x; k++) {
                if (k + 2 >= rooms[i].x && rooms[i].count == 0)break;
                allLayouts[i][j][k] = 'X';
                rooms[i].count++;
                if (rooms[i].count == 2) {
                    rooms[i].count = 0;
                    k++;
                }
            }
        }
    }
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < rooms[i].x; j += 4) {
            for (int k = 0; (rooms[i].y % 2 != 0) ? k < rooms[i].y + 1 : k < rooms[i].y; k++) {
                if (k + 2 >= rooms[i].y && rooms[i].count == 0)break;
                if (allLayouts[i][k][j] == '.' && allLayouts[i][k + 1][j] == '.') {
                    allLayouts[i][k][j] = 'X';
                    rooms[i].count++;
                    if (rooms[i].count == 2) {
                        rooms[i].count = 0;
                        k++;
                    }
                }
            }
        }
    }*/


    for (int i = 0; i < allLayouts.size(); i++) {
        for (int j = 0; j < rooms[i].y; j++) {
            for (int k = 0; k < rooms[i].x; k++) {
                res << allLayouts[i][j][k];
            }
            res << "\n";
        }
        res << "\n";
    }
}

void printArr(std::vector<std::vector<std::vector<char>>> allLayouts, Room* rooms, int size1) {
    std::cout << "\n\n\n";
    for (int i = 0; i < size1; i++) {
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
    l = "example";
    std::ifstream file("../level5_" + l + ".in");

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

        std::ofstream res("../level5_" + std::to_string(1) + "_res.out");
        writeResults(res, rooms, number);
        res.close();
    }
    file.close();
}

int main() {

    for (int i = 1; i <= 1; i++)
        processProblem_1(i);

    return 0;
}