#pragma once
#include <chrono>
#include <cstdint>
#include <mutex>
#include <vector>

// FTDI includes - adjust based on your installation
#ifdef _WIN32
    #include "ftd2xx.h"
#else
    #include <ftd2xx.h>
#endif

namespace scope {

class DataCollector {
public:
    using Clock = std::chrono::steady_clock;
    
    struct Result {
        std::uint64_t sample_count;
        std::vector<std::uint8_t> data;
        bool success;
    };

    explicit DataCollector(std::chrono::milliseconds sample_time,
                          std::mutex& out_mx,
                          std::mutex& data_mx);
    ~DataCollector();

    bool initialize_ftdi();
    Result run_until(Clock::time_point deadline);
    void close_ftdi();

private:
    bool read_sample(std::uint8_t& data);
    void print_scrolling_data(std::uint64_t sample_num, std::uint8_t data);

    std::chrono::milliseconds sample_time_;
    std::mutex& out_mx_;
    std::mutex& data_mx_;
    FT_HANDLE ftdi_handle_;
    std::vector<std::uint8_t> collected_data_;
    bool ftdi_open_;
};

} // namespace scope