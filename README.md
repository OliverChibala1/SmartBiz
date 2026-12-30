# SmartBiz

SmartBiz is a C++17 terminal application for a small retail shop in Zambia.
It tracks stock, sales and gross profit in Zambian kwacha. A sale reduces
the available stock and records the unit cost and selling price at the
time of sale. Monetary amounts are stored as integer ngwee.

## Build and run on Linux

Install CMake 3.16 or later and a C++17 compiler. Python 3 is optional for
the reporting tests. From the repository root, run

```bash
cmake -S . -B build
cmake --build build
cd build
./smartbiz
```

Run from the build directory so SmartBiz can find its local data folder.
CMake seeds it with 20 products and three sample sales on first setup.
The application saves changes there, including dated stock snapshots.
Keep a backup of this folder before deleting a build.

## Try a sale

1. Choose 3 and search for P001. The sample starts with 27 units of cooking oil.
2. Choose 6, enter P001 and sell 2 units. Expect K110 revenue, K20 gross profit and 25 units left.
3. Choose 8 to see the cumulative totals. Choose 0 to exit, reopen the app and check P001 again.

Use option 5 for low stock, 10 for sales by date, 11 for daily stock and 12
to sort by product name, selling price or quantity.

## Tests

From the build directory, run `ctest --output-on-failure`. Four C++ smoke
tests exercise products, inventory, sales and file handling. A Python test
checks daily reports, invalid dates, sorting and data preservation on a
temporary copy of the fixtures.

## Design and limitations

- `src/` and `include/` contain the menu, product model, inventory, sales,
  reporting and file handling code.
- `sample-data/` contains demo records. Use fictional examples only.
- Historical stock reports require a saved snapshot for the requested day.
- This is a single-user prototype. Stock and sales files are written
  separately, so a failed save can leave them inconsistent.

## Project background

This practice project is based on the small-business sales and stock
management problem in the ICT-4410 C++ programming assignment from the
University of Zambia and David Livingstone College of Education. I used
ChatGPT for assistance with reporting features, sorting, test cases,
sample inventory, build configuration and documentation.
