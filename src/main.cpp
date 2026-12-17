#include <iostream>
#include <cstdint>
#include <iomanip>
#include <string>

int main() {
    std::string workload_name;
    double size_gb = 0.0;
    double network_efficiency = 0.0;

    std::cout << "Workload name: ";
    std::getline(std::cin >> std::ws, workload_name);

    std::cout << "Size in GB: ";
    std::cin >> size_gb;

    std::cout << "Network efficiency rate (%): ";
    std::cin >> network_efficiency;

    constexpr double BYTES_PER_GB  = 1'000'000'000.0;
    constexpr double BYTES_PER_MIB = 1024.0 * 1024.0;
    constexpr double BYTES_PER_GIB = 1024.0 * 1024.0 * 1024.0;
    constexpr double BITS_PER_BYTE = 8.0;

    const uint64_t total_bytes = static_cast<uint64_t>(size_gb * BYTES_PER_GB);
    const double total_mib     = total_bytes / BYTES_PER_MIB;
    const double total_gib     = total_bytes / BYTES_PER_GIB;
    const double total_mbits   = (total_bytes * BITS_PER_BYTE) / 1'000'000.0;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n--- WORKLOAD SUMMARY ---\n";
    std::cout << "Workload   : " << workload_name << "\n";
    std::cout << "Size       : " << size_gb << " GB (decimal)\n";
    std::cout << "Bytes      : " << total_bytes << " B\n";
    std::cout << "MiB        : " << total_mib << " MiB\n";
    std::cout << "GiB        : " << total_gib << " GiB\n";
    std::cout << "Megabits   : " << total_mbits << " Mbits\n";
    std::cout << "Efficiency : " << network_efficiency << "%\n";

    constexpr double SPEED_4G            = 35.0;
    constexpr double SPEED_FIBER_UP      = 150.0;
    constexpr double SPEED_FIBER_DOWN    = 500.0;
    constexpr double SPEED_LAN_GIGABIT   = 1000.0;
    constexpr double SPEED_CORP_10GBE    = 10000.0;

    std::cout << "\n" << std::left  << std::setw(32) << std::setfill(' ') << "Scenario"
              << std::right << std::setw(12) << "Rate (MB/s)"
              << "   " << "Estimated Time\n";
    std::cout << std::string(64, '-') << "\n";

    {
        const double useful_4g = SPEED_4G * (network_efficiency / 100.0);
        const double mb_s_4g   = useful_4g / 8.0;
        const int64_t sec_4g   = static_cast<int64_t>(total_mbits / useful_4g + 0.5);
        const int64_t d = sec_4g / 86400, h = (sec_4g % 86400) / 3600, m = (sec_4g % 3600) / 60, s = sec_4g % 60;

        std::cout << std::left  << std::setw(32) << std::setfill(' ') << "Urban 4G (35 Mbps)"
                  << std::right << std::setw(12) << std::fixed << std::setprecision(2) << mb_s_4g
                  << "   " << std::setfill('0') << std::setw(2) << d << "d "
                  << std::setw(2) << h << "h " << std::setw(2) << m << "m " << std::setw(2) << s << "s\n";
    }

    {
        const double useful_fiber_up = SPEED_FIBER_UP * (network_efficiency / 100.0);
        const double mb_s_fiber_up   = useful_fiber_up / 8.0;
        const int64_t sec_fiber_up   = static_cast<int64_t>(total_mbits / useful_fiber_up + 0.5);
        const int64_t d = sec_fiber_up / 86400, h = (sec_fiber_up % 86400) / 3600,
                      m = (sec_fiber_up % 3600) / 60, s = sec_fiber_up % 60;

        std::cout << std::left  << std::setw(32) << std::setfill(' ') << "Home Fiber Upload (150 Mbps)"
                  << std::right << std::setw(12) << std::fixed << std::setprecision(2) << mb_s_fiber_up
                  << "   " << std::setfill('0') << std::setw(2) << d << "d "
                  << std::setw(2) << h << "h " << std::setw(2) << m << "m " << std::setw(2) << s << "s\n";
    }

    {
        const double useful_fiber_down = SPEED_FIBER_DOWN * (network_efficiency / 100.0);
        const double mb_s_fiber_down   = useful_fiber_down / 8.0;
        const int64_t sec_fiber_down   = static_cast<int64_t>(total_mbits / useful_fiber_down + 0.5);
        const int64_t d = sec_fiber_down / 86400, h = (sec_fiber_down % 86400) / 3600,
                      m = (sec_fiber_down % 3600) / 60, s = sec_fiber_down % 60;

        std::cout << std::left  << std::setw(32) << std::setfill(' ') << "Home Fiber Download (500 Mbps)"
                  << std::right << std::setw(12) << std::fixed << std::setprecision(2) << mb_s_fiber_down
                  << "   " << std::setfill('0') << std::setw(2) << d << "d "
                  << std::setw(2) << h << "h " << std::setw(2) << m << "m " << std::setw(2) << s << "s\n";
    }

    {
        const double useful_lan_gigabit = SPEED_LAN_GIGABIT * (network_efficiency / 100.0);
        const double mb_s_lan_gigabit   = useful_lan_gigabit / 8.0;
        const int64_t sec_lan_gigabit   = static_cast<int64_t>(total_mbits / useful_lan_gigabit + 0.5);
        const int64_t d = sec_lan_gigabit / 86400, h = (sec_lan_gigabit % 86400) / 3600,
                      m = (sec_lan_gigabit % 3600) / 60, s = sec_lan_gigabit % 60;

        std::cout << std::left  << std::setw(32) << std::setfill(' ') << "Gigabit LAN (1,000 Mbps)"
                  << std::right << std::setw(12) << std::fixed << std::setprecision(2) << mb_s_lan_gigabit
                  << "   " << std::setfill('0') << std::setw(2) << d << "d "
                  << std::setw(2) << h << "h " << std::setw(2) << m << "m " << std::setw(2) << s << "s\n";
    }

    {
        const double useful_corp_10gbe = SPEED_CORP_10GBE * (network_efficiency / 100.0);
        const double mb_s_corp_10gbe   = useful_corp_10gbe / 8.0;
        const int64_t sec_corp_10gbe   = static_cast<int64_t>(total_mbits / useful_corp_10gbe + 0.5);
        const int64_t d = sec_corp_10gbe / 86400, h = (sec_corp_10gbe % 86400) / 3600,
                      m = (sec_corp_10gbe % 3600) / 60, s = sec_corp_10gbe % 60;

        std::cout << std::left  << std::setw(32) << std::setfill(' ') << "Corporate 10GbE (10,000 Mbps)"
                  << std::right << std::setw(12) << std::fixed << std::setprecision(2) << mb_s_corp_10gbe
                  << "   " << std::setfill('0') << std::setw(2) << d << "d "
                  << std::setw(2) << h << "h " << std::setw(2) << m << "m " << std::setw(2) << s << "s\n";
    }

    return 0;
}