# University IT Support

Collaborative coursework · C++17

A discrete-time simulation that prioritizes and assigns campus support requests. It tracks technician availability, scheduled cancellations, and completion statistics.

## Run on Windows

```powershell
g++ -std=c++17 (Get-ChildItem -File -Filter *.cpp).FullName -o phase2.exe
.\phase2.exe
```

Try `tests/Input01.txt`, enter a separate output filename such as `Result01.txt`, and choose mode 2 for a silent run. The [tests directory](tests) has six input and expected-output pairs. Mode 1 shows the simulation step by step.
