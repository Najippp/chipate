#include <iostream>
#include <chrono>
#include <cstring>
#include <thread>
#include <string>

#include "io.hpp"
#include "memory.hpp"
#include "decoder.hpp"
#include "processor.hpp"

int main () {
    IO io{};
    Memory memory = Memory();
    Chip8_Processor processor;

    std::string user_input;
    std::cout << "Enter ROM file name: ";
    if (!std::getline(std::cin, user_input)) return 1;

    std::string filepath = "../ROM/" + user_input;
    memory.Load_Program(filepath);

    if (!io.Init()) {
        std::cerr << "Error initializing SDL" << SDL_GetError() << std::endl;
        return 1;
    }

    decltype(io.pixels) rendered_pixels{};
    bool first_frame = true;
    while (io.Is_Running()) {
        io.Get_Event();
        processor.Execute(memory, io);

        if (first_frame || std::memcmp(rendered_pixels, io.pixels, sizeof(rendered_pixels)) != 0) {
            io.Render();
            std::memcpy(rendered_pixels, io.pixels, sizeof(rendered_pixels));
            first_frame = false;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    io.Free();
    return 0;
}
