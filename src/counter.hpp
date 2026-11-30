#pragma once

#include "godot_cpp/classes/ref_counted.hpp"

class Counter : public godot::RefCounted {
    GDCLASS(Counter, godot::RefCounted)
public:
protected:
    static void _bind_methods();
private:
	int count = 0;
    int get_count() const;
    void set_count(const int &value);
    void override_count(const int &value);
    bool tick();
};
