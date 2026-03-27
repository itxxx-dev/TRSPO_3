#include <fstream>
#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <chrono>
using namespace std;
mutex mut1;
int64_t current_number = 2;
int k;
vector<int64_t> thread_results(100);

void gipoteza(int thread_number) {
    int64_t total_steps_amount = 0;
    while (true) {
        int64_t number;
        mut1.lock();
        if (current_number!=10000001) {
            number = current_number;
            current_number++;
        }
        else {
            mut1.unlock();
            break;
        }
        mut1.unlock();
        int64_t steps_per_number = 0;
        while (number!=1) {
            if (number % 2 == 0) {
                number = number/2;
                steps_per_number++;
            } else {
                number = 3*number+1;
                steps_per_number++;
            }
        }
        total_steps_amount+=steps_per_number;

    }
    thread_results.at(thread_number) = total_steps_amount;

}
struct Result {
    double mediary;
    double elapsed_time;
    int64_t threads_amount;
};







int main() {
    vector<Result> results;
    cout << "Enter amount of launchs: ";
    int launchs = 0;
    cin >> launchs;


    for (int j = 0; j<launchs; j++) {
        cout << "Enter threads amount: ";
        cin >> k;
        thread_results.resize(k);
        vector<thread> threads(k);
        auto start_time = chrono::high_resolution_clock::now();
        for (int i = 0; i<k; i++) {
            threads.at(i) = thread(gipoteza, i);
        }
        for (int i = 0; i<k; i++) {
            threads.at(i).join();
        }

        auto end_time = chrono::high_resolution_clock::now();
        chrono::duration<double> elapsed = end_time - start_time;

        double mediary = 0;
        for (int i = 0; i<k; i++) {
            mediary += thread_results.at(i);
        }
        cout << "Total steps amount: " << mediary << endl;
        mediary = mediary/10000000.0;
        cout << "Average steps amount: " << mediary << endl;
        cout << "Elapsed time: " << elapsed.count() << " seconds" << endl;
        results.push_back({.mediary = mediary, .elapsed_time = elapsed.count(), .threads_amount = k});
        thread_results.clear();
        current_number = 2;
    }
    ofstream my_file("gipoteza_results.csv");
    for (int i = 0; i<launchs; i++) {
        if (i!=launchs-1) {
            my_file << results.at(i).threads_amount << ",";
        } else {
            my_file << results.at(i).threads_amount << "\n";
        }
    }
    for (int i = 0; i<launchs; i++) {
        if (i!=launchs-1) {
            my_file << results.at(i).elapsed_time << ",";
        } else {
            my_file << results.at(i).elapsed_time << "\n";
        }
    }
    cout << "done" << endl;
    return 0;
}