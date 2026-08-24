#include <iostream>
#include <vector>
#include <thread>

using namespace std;

const int WIDTH = 10;
const int HEIGHT = 6;

enum RobotState {
    CLEANING,
    GO_TO_BASE,
    CHARGING,
    OUT_OF_BATTERY
};

class Saugroboter {
public:
    int x, y;
    int akku;
    RobotState state;
    int base_x, base_y;

    Saugroboter(int start_x, int start_y, int b_x, int b_y) {
        x = start_x;
        y = start_y;
        base_x = b_x;
        base_y = b_y;

        akku = 100;
        state = CLEANING;
    }

    void update(vector<vector<int>>& feld) {

        if (state == OUT_OF_BATTERY) {
            return;
        }

        if (state != CHARGING) {
            akku--;
        }

        if (akku <= 0) {
            akku = 0;
            state = OUT_OF_BATTERY;
            return;                
        }

        else if (akku < 15 && state == CLEANING) {
            state = GO_TO_BASE;
        }

        switch (state) {


        case CLEANING:

            if (feld[y][x] == 1) {
                feld[y][x] = 0;
            }

            {
                int dx = (rand() % 3) - 1;
                int dy = (rand() % 3) - 1;

                int next_x = x + dx;
                int next_y = y + dy;

                if (next_x < 1) next_x = 1;
                if (next_x >= WIDTH - 1) next_x = WIDTH - 2;
                if (next_y < 1) next_y = 1;
                if (next_y >= HEIGHT - 1) next_y = HEIGHT - 2;

                bool ist_wand = (feld[next_y][next_x] == 2);
                bool ist_basis = (next_x == base_x && next_y == base_y);

                if (!ist_wand && !ist_basis) {
                    x = next_x;
                    y = next_y;
                }
            }
            break;


        case GO_TO_BASE:

        {
            int next_x = x;
            int next_y = y;

            if (x < base_x) next_x++;
            else if (x > base_x) next_x--;

            if (y < base_y) next_y++;
            else if (y > base_y) next_y--;

            if (feld[next_y][next_x] != 2) {
                x = next_x;
                y = next_y;
            }
            else {
                if (feld[y][next_x] != 2 && next_x != x) {
                    x = next_x;
                }
                else if (feld[next_y][x] != 2 && next_y != y) {
                    y = next_y;
                }
                else {
                    int rx = x + ((rand() % 3) - 1);
                    int ry = y + ((rand() % 3) - 1);
                    if (rx >= 1 && rx < WIDTH - 1 && ry >= 1 && ry < HEIGHT - 1 && feld[ry][rx] != 2) {
                        x = rx;
                        y = ry;
                    }
                }
            }
        }

        if (x == base_x && y == base_y) {
            state = CHARGING;
        }

        break;


        case CHARGING:

            akku += 10;

            if (akku >= 100) {
                akku = 100;
                state = CLEANING;
            }

            break;
        }
    }
};



void render(const vector<vector<int>>& feld,
    const Saugroboter& robot) {

    cout << "\033[H";

    cout << "--- SAUGROBOTER SIMULATION ---" << endl;

    cout << "Akku: "
        << robot.akku
        << "% | Status: ";

    if (robot.state == CLEANING) {
        cout << "CLEANING   ";
    }
    else if (robot.state == GO_TO_BASE) {
        cout << "GO_TO_BASE ";
    }
    else if (robot.state == CHARGING) {
        cout << "CHARGING   ";
    }
    else {
        cout << "OUT_OF_BATTERY   ";
    }

    cout << "\n\n";


    for (int i = 0; i < HEIGHT; i++) {

        for (int j = 0; j < WIDTH; j++) {

            if (i == robot.y && j == robot.x) {
                cout << "R ";
            }
            else if (i == robot.base_y && j == robot.base_x) {
                cout << "B ";
            }
            else if (feld[i][j] == 2) {
                cout << "# "; 
            }
            else if (feld[i][j] == 1) {
                cout << ". ";
            }
            else {
                cout << "  ";
            }
        }

        cout << endl;
    }

    // Принудительно выводим кадр
    //cout.flush();
}


int main() {

    srand(time(0));

    vector<vector<int>> spielfeld = {
        {2, 2, 2, 2, 2, 2, 2, 2, 2, 2},
        {2, 0, 1, 0, 2, 0, 1, 2, 1, 2},
        {2, 1, 0, 1, 2, 1, 0, 2, 0, 2},
        {2, 0, 1, 0, 1, 0, 1, 0, 1, 2},
        {2, 0, 1, 0, 0, 0, 0, 0, 0, 2},
        {2, 2, 2, 2, 2, 2, 2, 2, 2, 2}
    };

    Saugroboter robot(1, 1, 8, 4);

    string choice;
    bool first_run = true;

    string command;
    cout << "Enter 'start' to begin the simulation: ";
    while (cin >> command && command != "start") {
        cout << "Invalid command. Enter 'start': ";
    }

    do {
        
        if (!first_run) {
            robot.x = robot.base_x;
            robot.y = robot.base_y;
            robot.akku = 100;
            robot.state = CLEANING;
        }
        first_run = false;

        cout << "\033[2J";
        cout << "\033[H";

        

        cout << "\033[2J";
        cout << "\033[H";


        for (int step = 0; step < 150; step++) {

            render(spielfeld, robot);

            robot.update(spielfeld);

            this_thread::sleep_for(
                chrono::milliseconds(400)
            );
        }

        cout << "\nSimulation loop finished. Do you want to start cleaning again? (yes/no): ";
        cin >> choice;

    } while (choice == "yes" || choice == "y");

    cout << "\nSimulation permanently ended. Goodbye!" << endl;

    return 0;
}