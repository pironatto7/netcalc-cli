# netcalc-cli

> A C++20 command-line calculator for network bandwidth, transfer time estimation, and decimal-to-binary storage conversion.

## Features

- **Storage Unit Conversion:** Converts decimal `GB` ($10^9$ bytes) into exact `Bytes`, `MiB` ($2^{20}$ bytes), `GiB` ($2^{30}$ bytes), and `Megabits`.
- **Protocol Overhead Modeling:** Applies a configurable network efficiency percentage (e.g., `94%` for TCP/IP overhead) to calculate real useful throughput.
- **Multi-Scenario Comparison Table:** Outputs an aligned ASCII table comparing transfer times (`DDd HHh MMm SSs`) across 5 real-world network profiles:
  - Urban 4G (`35 Mbps`)
  - Home Fiber Upload (`150 Mbps`)
  - Home Fiber Download (`500 Mbps`)
  - Gigabit LAN (`1,000 Mbps`)
  - Corporate 10GbE (`10,000 Mbps`)

## Technical Concepts: GB vs GiB and Mbps vs MB/s

- **GB vs GiB (Storage):** Drive manufacturers advertise capacity in decimal **Gigabytes** ($1\text{ GB} = 10^9\text{ bytes}$), whereas operating systems (Windows/Linux) report capacity in binary **Gibibytes** ($1\text{ GiB} = 2^{30}\text{ bytes}$). That is why a "1 TB" (`1,000 GB`) drive shows up as `931.32 GiB` in your OS.
- **Mbps vs MB/s (Bandwidth):** Internet providers sell speeds in **Megabits per second (Mbps)**, while file transfers are measured in **Megabytes per second (MB/s)**. Since $1\text{ Byte} = 8\text{ bits}$, a `500 Mbps` connection has a theoretical maximum of `62.50 MB/s` (before protocol overhead).

## Build and Run

Requirements: A C++20-compatible compiler (`g++` or `clang++`).

```bash
g++ -std=c++20 -Wall -Wextra src/main.cpp -o netcalc
./netcalc
```

On Windows (PowerShell/CMD):

```powershell
g++ -std=c++20 -Wall -Wextra src/main.cpp -o netcalc.exe
.\netcalc.exe
```

## Example Output

```text
Workload name: Windows Database
Size in GB: 845
Network efficiency rate (%): 98

--- WORKLOAD SUMMARY ---
Workload   : Windows Database
Size       : 845.00 GB (decimal)
Bytes      : 845000000000 B
MiB        : 805854.80 MiB
GiB        : 786.97 GiB
Megabits   : 6760000.00 Mbits
Efficiency : 98.00%

Scenario                         Rate (MB/s)   Estimated Time
----------------------------------------------------------------
Urban 4G (35 Mbps)                      4.29   02d 06h 44m 45s
Home Fiber Upload (150 Mbps)           18.38   00d 12h 46m 26s
Home Fiber Download (500 Mbps)         61.25   00d 03h 49m 56s
Gigabit LAN (1,000 Mbps)              122.50   00d 01h 54m 58s
Corporate 10GbE (10,000 Mbps)        1225.00   00d 00h 11m 30s
```

## License

MIT
