#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <chrono>
#include <random>
#include <cstdlib>

using namespace std;

mutex m;

class Horse {
    private:
        int num;
        int position;
        
        static int numHorses;
    public:
        Horse(int n) : num(n), position(0) {numHorses++;}

        void operator()() {
            for (int i = 0; i < 100; ++i) {
                bool moved = false;
                while (!moved) {
                    this_thread::sleep_for(chrono::milliseconds(100));
                    if (rand() % 2 == 0) {
                        position++;
                        moved = true;
                    }
                }

                {
                    lock_guard<mutex> lock(m);
                    
                    cout << "\33[" + to_string(numHorses - (num - 1)) + "A";
                    cout << "\033[2K\r";

                    for (int j = 0; j <= 100; ++j) {
                        if (j == position) {
                            cout << "H" << num;
                        }
                        else {
                            cout << " ";
                        }
                    }

                    cout << "\33[" + to_string(numHorses - (num - 1)) + "B" << flush;
                    
                }
            }
        }
};

int Horse::numHorses = 0;

int main() {
    int num_horses = 0;
    vector<thread> horses;

    while (num_horses <= 0) {
        cout << "Enter the number of horses: ";
        cin >> num_horses;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            num_horses = 0;
        }

        if (num_horses <= 0) {
            system("clear");
            cout << "Invalid input. Please enter a positive integer." << endl;
        }
    }

    cout << "\033[?25l";
    cout << "Start ----------------------------------------------------------------------------------------- Finish" << endl;

    for (int i = 0; i < num_horses; ++i) {
        horses.emplace_back(Horse(i + 1));
        cout << endl;
    }

    for (auto& t : horses) {
        t.join();
    }

    cout << "\033[?25h";
    return 0;
}