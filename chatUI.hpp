#pragma once
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include <atomic>
#include <chrono>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#include <functional>

using namespace ftxui;

class UI
{
private:
    ftxui::ScreenInteractive screen ;
    int cursor = 0;
    std::mutex mtx;
    std::string input_text;
    std::vector<std::string> messages;
    ftxui::Component renderer;
    ftxui::Component layout;
    

public:

    using sendHandle = std::function<void(const std::string&)>;

    UI ()
    : screen (ftxui::ScreenInteractive::Fullscreen())
    {
        using namespace ftxui;
        InputOption opt;
        opt.cursor_position = &cursor;
        opt.multiline = false;
        opt.on_enter = [this]
        {
            if(input_text.empty()) return;                  // if input is not taken no pt in clearing
            //if(input_text == "BYE"){screen.ExitLoopClosure()(); return;}                   
                std::string line = input_text;
                input_text.clear();                         // clearing the previous text
                cursor = 0;                                 // resetting the cursor though it's obivious
                std::lock_guard lk(mtx);
                messages.push_back("You: " + line);
        };
        auto input = Input(&input_text, "type a message", opt);         
        layout = Renderer( input, [this, input] { return render(input);} ) ;
        layout = CatchEvent(layout, [this](Event e) {
            if (e == Event::Escape) {
                screen.ExitLoopClosure()();
                return true;
            }
            return false;
        });
    }
    void run()
    {
        screen.Loop(layout);
    }
    void add_msg(std::string msg)
    {
        std::scoped_lock lock(mtx);
        messages.push_back(msg);
        //screen.PostEvent(ftxui::Event::Custom);
    }

private:
    ftxui::Element render(const ftxui::Component& input)
    {
        using namespace ftxui;
        Elements lines;
        {
            std::lock_guard lk(mtx);
            for (auto& m : messages) lines.push_back(ftxui::paragraph(m));
        }
            return vbox(
            vbox(lines)|
            color(Color::LightYellow3)| bgcolor(Color::Blue1) | yframe | flex,
            hbox({text("> "), input->Render()})|
            color(Color::Green3) |
            bgcolor(Color::RGB(30, 30, 46)) |
            borderStyled(ftxui::BorderStyle::DOUBLE, Color::Cyan)            
        );
    }
};