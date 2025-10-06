#include "interrupts.hpp"
#include <fstream>
#include <string>
#include <iostream>

int main(int argc, char* argv[]) {
    // Set standard values (customize as needed)
    const int CTX_SAVE = 10; // ms for context save/restore

    if (argc < 4) {
        std::cerr << "Usage: ./bin/interrupts <trace> <vector_table> <device_table> [output file]\n";
        return 1;
    }

    // Parse argument files (trace, vector table, device table)
    auto [vectors, delays] = parse_args(argc, argv);

    std::ifstream inputfile(argv[1]);
    std::string trace;
    std::string execution;
    int current_time = 0;

    // Loop through trace.txt lines
    while(std::getline(inputfile, trace)) {
        auto [activity, value] = parse_trace(trace);

        // Trim whitespace
        activity.erase(0, activity.find_first_not_of(" \t\r\n"));
        activity.erase(activity.find_last_not_of(" \t\r\n") + 1);

        if(activity == "CPU") {
            // Simulate CPU burst
            execution += std::to_string(current_time) + ", " + std::to_string(value) + ", CPU burst\n";
            current_time += value;
        }
        else if(activity == "SYSCALL") {
            int dev = value;
            execution += std::to_string(current_time) + ", 1, switch to kernel mode\n";
            current_time += 1;

            execution += std::to_string(current_time) + ", " + std::to_string(CTX_SAVE) + ", context saved\n";
            current_time += CTX_SAVE;

            execution += std::to_string(current_time) + ", 1, find vector " + std::to_string(dev) + "\n";
            current_time += 1;

            execution += std::to_string(current_time) + ", 1, load address " + vectors.at(dev) + " into PC\n";
            current_time += 1;

            execution += std::to_string(current_time) + ", " + std::to_string(delays.at(dev)) + ", ISR for device " + std::to_string(dev) + "\n";
            current_time += delays.at(dev);

            execution += std::to_string(current_time) + ", " + std::to_string(CTX_SAVE) + ", context restored\n";
            current_time += CTX_SAVE;

            execution += std::to_string(current_time) + ", 1, IRET\n";
            current_time += 1;
        }
        else if(activity == "END_IO") {
            int dev = value;
            execution += std::to_string(current_time) + ", 0, END_IO complete for device " + std::to_string(dev) + "\n";
            // No time advance for END_IO event
        }
    }
    inputfile.close();

    // Determine output file name
    std::string outfilename = "execution.txt";
    if (argc >= 5)
        outfilename = argv[4];

    // Save to custom output
    std::ofstream fout(outfilename);
    if (fout.is_open()) {
        fout << execution;
        fout.close();
    } else {
        std::cerr << "Could not open output file: " << outfilename << std::endl;
    }

    return 0;
}
