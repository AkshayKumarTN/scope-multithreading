#include "scopeTimer.h"
#include "scopeDataCollector.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <mutex>
#include <cstdlib>
#include <ctime>

struct Config {
    std::chrono::milliseconds sample_time{1};
    std::chrono::seconds wait_time{5};
    bool valid{false};
};

Config parse_command(int argc, char* argv[]) {
    Config cfg;
    cfg.sample_time = std::chrono::milliseconds(1);
    cfg.wait_time = std::chrono::seconds(5);
    cfg.valid = true;
    
    std::cout << "Command: scope start, sampleTime=" << cfg.sample_time.count() 
              << "ms, wait=" << cfg.wait_time.count() << "s, stop\n\n";
    
    return cfg;
}

int main(int argc, char* argv[]) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

#if defined(_WIN32)
    const char* os = "Windows";
#elif defined(__APPLE__)
    const char* os = "macOS";
#elif defined(__linux__)
    const char* os = "Linux";
#else
    const char* os = "Unknown OS";
#endif
    
    std::cout << "=== Multi-Threaded FTDI Scope ===\n";
    std::cout << "Running on " << os << "\n\n";

    Config cfg = parse_command(argc, argv);
    if (!cfg.valid) {
        std::cerr << "Invalid configuration\n";
        return 1;
    }

    std::mutex cout_mx;
    std::mutex data_mx;

    scope::DataCollector collector(cfg.sample_time, cout_mx, data_mx);
    bool ftdi_ready = collector.initialize_ftdi();
    
    if (!ftdi_ready) {
        std::lock_guard<std::mutex> lk(cout_mx);
        std::cout << "[scope] Continuing with simulated data...\n\n" << std::flush;
    }

    scope::Timer timer(cfg.wait_time, cout_mx);
    timer.start();

    auto result = collector.run_until(timer.deadline());

    timer.join();

    {
        std::lock_guard<std::mutex> lk(cout_mx);
        std::cout << "\n=== Collection Complete ===\n";
        std::cout << "Total samples collected: " << result.sample_count << "\n";
        std::cout << "Buffer size: " << result.data.size() << " bytes\n";
        std::cout << "Duration: " << cfg.wait_time.count() << " seconds\n";
        
        if (result.data.size() > 0) {
            std::cout << "\nFirst 10 samples: ";
            for (size_t i = 0; i < std::min(result.data.size(), size_t(10)); ++i) {
                std::cout << "0x" << std::hex << std::setw(2) 
                          << std::setfill('0') << static_cast<int>(result.data[i]) 
                          << std::dec << " ";
            }
            std::cout << "\n";
            
            if (result.data.size() > 10) {
                std::cout << "Last 10 samples:  ";
                for (size_t i = result.data.size() - 10; i < result.data.size(); ++i) {
                    std::cout << "0x" << std::hex << std::setw(2) 
                              << std::setfill('0') << static_cast<int>(result.data[i]) 
                              << std::dec << " ";
                }
                std::cout << "\n";
            }
        }
        std::cout << "\n[main] Program finished successfully\n";
    }

    collector.close_ftdi();
    return 0;
}
