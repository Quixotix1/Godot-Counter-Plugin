#include "counter.hpp"

#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/object.hpp"
#include "godot_cpp/core/gdextension_interface_loader.hpp"

using namespace godot;

void Counter::_bind_methods() 
{
    ClassDB::bind_method(D_METHOD("get_count"), &Counter::get_count);
    ClassDB::bind_method(D_METHOD("set_count", "value"), &Counter::set_count);
    ClassDB::bind_method(D_METHOD("override_count", "value"), &Counter::override_count);
    ClassDB::bind_method(D_METHOD("tick"), &Counter::tick);

    ADD_SIGNAL(MethodInfo("ticked", PropertyInfo(Variant::BOOL, "count_is_zero")));
}

int Counter::get_count() const 
{
    return count;
}

void Counter::set_count(const int &value) 
{
    if (count != 0) {
        gdextension_interface::print_warning(
            "Counter.set_count() is being accessed, but count is not zero. Use override_count(value) function to directly modify the count.",
            "Counter::set_count(const int &value)",
            "Godot-Counter-Plugin/src/counter.cpp",
            24,
            true
        );
        return;
    }
    count = value;
}

void Counter::override_count(const int &value) 
{
    print_line("Counter has been overridden.");
    count = value;
}

bool Counter::tick() 
{
    if (count < 1) {
        gdextension_interface::print_warning(
            "Count is not greater than zero, but tick() is being accessed. The ticked signal will not be emitted.", 
            "Counter::tick()", 
            "Godot-Counter-Plugin/src/counter.cpp", 
            45, 
            true
        );
        return false;
    }

    count -= 1;
    emit_signal("ticked", count == 0);
    return count == 0;
}
