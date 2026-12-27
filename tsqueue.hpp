#pragma once
#include <deque>
#include <string>
#include <mutex>
#include <iostream>
#include "ansi.hpp"

class queue
{
private: 
std::deque<std::string> box;

public:
std::mutex m1;
void put_msg(std::string msg)
{
    std::scoped_lock lock(m1);
    box.push_back(msg + '\n');
}
std::string read_from_box()
{
    if(!box.empty())
    {
        std::scoped_lock lock(m1);
        std::string msg = box.front();
        box.pop_front();
        return msg;
    }
    else
    {
        std::cout << ansi::style::bold << ansi::fg::bright_red <<"can't read from empty queue hence, " << ansi::reset;
        return "null";
    }
}
};

// int main()

// {
//     queue q1;
//     q1.put_msg("hiii");
//     q1.put_msg("hello");
//     for(auto i{4};--i>0;)
//     {
//         std::string msg = q1.read_from_box();
//         std::cout << ansi::fg::bright_green << ansi::style::italic << msg << ansi::reset;
//     }
//     return 0;
// }