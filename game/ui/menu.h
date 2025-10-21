#ifndef MENU_H
#define MENU_H

#include "ui/button.h"

struct menu_action
{
    std::string type; /// load or quit
    std::string path; /// if load
};

struct menu_item
{
    eng::ui::button btn_;
    menu_action action_;
};

struct menu
{

    void add_item (const menu_item & item) { items_.push_back (item); }

    void bind (std::function<void (const std::string&)> on_start_level,
               std::function<void ()> on_quit)
    {
        for (auto & it : items_)
        {
            if (it.action_.type == "load")
                it.btn_.set_on_click (
                    [cb = on_start_level, path = it.action_.path] { cb (path); });
            if (it.action_.type == "quit")
                it.btn_.set_on_click ([cb = on_quit] { cb (); });
            else
                it.btn_.set_on_click (nullptr);
        }
    }

    void clear () { items_.clear (); }

    void update (eng::core::platform::input_system & input)
    {
        for (auto & it : items_) it.btn_.update (input);
    }

    void draw (cv::Mat & frame) const
    {
        for (auto & it : items_) it.btn_.draw (frame);
    }

private:
    std::vector<menu_item> items_;
};

#endif // MENU_H