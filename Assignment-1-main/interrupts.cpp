#include "interrupts.hpp"

int main(int argc, char* argv[]) {
    // Set standard values (customize as needed)
    const int CTX_SAVE = 10; // ms for context save/restore

    // Parse argument files (trace, vector table, device table)
    auto [vectors, delays] = parse_args(argc, argv);

    std::ifstream inputfile(argv[1]);
    std::string trace;
    std::string execution;
    int current_time = 0;

    // Loop through trace.txt lines
    while(std::getline(inputfile, trace)) {
        auto [activity, value] = parse_trace(trace);

        if(activity == "CPU") {
            // Simulate CPU burst
            execution += std::to_string(current_time) + ", " + std::to_string(value) + ", CPU burst\n";
            current_time += value;
        }
        else if(activity == "SYSCALL") {
            int dev = value;

            // Step 1: Switch to kernel mode
            execution += std::to_string(current_time) + ", 1, switch to kernel mode\n";
            current_time += 1;

            // Step 2: Save context
            execution += std::to_string(current_time) + ", " + std::to_string(CTX_SAVE) + ", context saved\n";
            current_time += CTX_SAVE;
            
            // Step 3: Find vector
            execution += std::to_string(current_time) + ", 1, find vector " + std::to_string(dev) + "\n";
            current_time += 1;
            
            // Step 4: Load ISR address for device
            execution += std::to_string(current_time) + ", 1, load address " + vectors.at(dev) + " into PC\n";
            current_time += 1;
            
            // Step 5: Run ISR (device-specific)
            execution += std::to_string(current_time) + ", " + std::to_string(delays.at(dev)) + ", ISR for device " + std::to_string(dev) + "\n";
            current_time += delays.at(dev);
            
            // Step 6: Restore context
            execution += std::to_string(current_time) + ", " + std::to_string(CTX_SAVE) + ", context restored\n";
            current_time += CTX_SAVE;
            
            // Step 7: IRET instruction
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
    
    //std::cout << "Execution string contents:\n" << execution << std::endl;
    write_output(execution);
    return 0;
}
