#include "scopeDataCollector.h"
#include <iostream>
#include <iomanip>
#include <thread>

namespace scope {

DataCollector::DataCollector(std::chrono::milliseconds sample_time,
                            std::mutex& out_mx,
                            std::mutex& data_mx)
  : sample_time_(sample_time),
    out_mx_(out_mx),
    data_mx_(data_mx),
    ftdi_handle_(nullptr),
    ftdi_open_(false) {
    collected_data_.reserve(10000);
}

DataCollector::~DataCollector() {
    close_ftdi();
}

bool DataCollector::initialize_ftdi() {
    FT_STATUS status = FT_Open(0, &ftdi_handle_);
    
    if (status != FT_OK) {
        std::lock_guard<std::mutex> lk(out_mx_);
        std::cout << "[scope] ERROR: Cannot open FTDI device (status=" 
                  << status << ")\n";
        std::cout << "[scope] Running in SIMULATION mode\n" << std::flush;
        ftdi_open_ = false;
        return false;
    }

    FT_SetBaudRate(ftdi_handle_, 9600);
    FT_SetDataCharacteristics(ftdi_handle_, FT_BITS_8, FT_STOP_BITS_1, FT_PARITY_NONE);
    FT_SetTimeouts(ftdi_handle_, 100, 100);
    FT_Purge(ftdi_handle_, FT_PURGE_RX | FT_PURGE_TX);

    {
        std::lock_guard<std::mutex> lk(out_mx_);
        std::cout << "[scope] FTDI device opened successfully\n" << std::flush;
    }
    
    ftdi_open_ = true;
    return true;
}

void DataCollector::close_ftdi() {
    if (ftdi_open_ && ftdi_handle_) {
        FT_Close(ftdi_handle_);
        ftdi_open_ = false;
    }
}

bool DataCollector::read_sample(std::uint8_t& data) {
    if (!ftdi_open_) {
        data = static_cast<std::uint8_t>(rand() % 256);
        return true;
    }

    DWORD bytes_read = 0;
    FT_STATUS status = FT_Read(ftdi_handle_, &data, 1, &bytes_read);
    
    return (status == FT_OK && bytes_read == 1);
}

void DataCollector::print_scrolling_data(std::uint64_t sample_num, std::uint8_t data) {
    std::lock_guard<std::mutex> lk(out_mx_);
    std::cout << "[scope] Sample #" << std::setw(6) << sample_num 
              << ": 0x" << std::hex << std::setw(2) << std::setfill('0') 
              << static_cast<int>(data) << std::dec << std::setfill(' ')
              << " (" << static_cast<int>(data) << ")\n" << std::flush;
}

DataCollector::Result DataCollector::run_until(Clock::time_point deadline) {
    std::uint64_t sample_count = 0;
    auto next_sample = Clock::now();
    
    const auto display_interval = std::chrono::milliseconds(100);
    auto next_display = Clock::now() + display_interval;

    {
        std::lock_guard<std::mutex> lk(out_mx_);
        std::cout << "[scope] Starting data collection (sample every " 
                  << sample_time_.count() << "ms)\n" << std::flush;
    }

    while (Clock::now() < deadline) {
        auto now = Clock::now();
        
        if (now >= next_sample) {
            std::uint8_t sample_data;
            
            if (read_sample(sample_data)) {
                {
                    std::lock_guard<std::mutex> lk(data_mx_);
                    collected_data_.push_back(sample_data);
                }
                ++sample_count;

                if (now >= next_display) {
                    print_scrolling_data(sample_count, sample_data);
                    next_display = now + display_interval;
                }
            }
            
            next_sample += sample_time_;
            
            if (next_sample < now) {
                next_sample = now + sample_time_;
            }
        }
        
        std::this_thread::sleep_for(std::chrono::microseconds(100));
    }

    {
        std::lock_guard<std::mutex> lk(out_mx_);
        std::cout << "[scope] Data collection complete\n" << std::flush;
    }

    std::lock_guard<std::mutex> lk(data_mx_);
    return {sample_count, collected_data_, true};
}

}
