/* SPDX-License-Identifier: MIT */
// A short test for the native compiler. The larger hosted.cc exercises the
// library in detail. This one also checks the ordering of startup and exit.
#include <algorithm>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

namespace {
std::vector<int> values = {4, 1, 3, 2};
const std::string message = "native libc++ passed";
struct Witness {
    ~Witness() { std::cout << "native destructor passed" << std::endl; }
} witness;
}

int main() {
    std::thread worker([] { std::sort(values.begin(), values.end()); });
    worker.join();
    if (values != std::vector<int>{1, 2, 3, 4})
        return 1;
    std::cout << message << std::endl;
    return 0;
}
