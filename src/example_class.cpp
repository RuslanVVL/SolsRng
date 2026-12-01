#include "example_class.h"

void ExampleClass::_bind_methods() {
	godot::ClassDB::bind_method(D_METHOD("print_type", "variant"), &ExampleClass::print_type);
	godot::ClassDB::bind_method(D_METHOD("roll_word"), &ExampleClass::roll_word);
	godot::ClassDB::bind_method(D_METHOD("get_rolls"), &ExampleClass::get_rolls);
	godot::ClassDB::bind_method(D_METHOD("get_preview_word"), &ExampleClass::get_preview_word);
	godot::ClassDB::bind_method(D_METHOD("get_inventory_dict"), &ExampleClass::get_inventory_dict);
	godot::ClassDB::bind_method(D_METHOD("get_save_string"), &ExampleClass::get_save_string);
	godot::ClassDB::bind_method(D_METHOD("set_save_string", "data"), &ExampleClass::set_save_string);
	godot::ClassDB::bind_method(D_METHOD("get_sorted_inventory_text"), &ExampleClass::get_sorted_inventory_text);
	godot::ClassDB::bind_method(godot::D_METHOD("use_heavenly"), &ExampleClass::use_heavenly);
	godot::ClassDB::bind_method(godot::D_METHOD("use_godlike"), &ExampleClass::use_godlike);
	godot::ClassDB::bind_method(godot::D_METHOD("get_heavenly"), &ExampleClass::get_heavenly);
	godot::ClassDB::bind_method(godot::D_METHOD("get_godlike"), &ExampleClass::get_godlike);
	godot::ClassDB::bind_method(godot::D_METHOD("get_potion_luck"), &ExampleClass::get_potion_luck);

}

void ExampleClass::print_type(const Variant &p_variant) const {
	print_line(vformat("Type: %d", p_variant.get_type()));
}

int ExampleClass::get_rolls() const {
    return core.get_roll_count();
}

String ExampleClass::roll_word() {
    Word w = core.roll();
    return String::utf8(w.name.c_str());
}

String ExampleClass::get_preview_word() {
    return String::utf8(core.get_random_preview().c_str());
}

Dictionary ExampleClass::get_inventory_dict() const {
    Dictionary dict;
    for (const auto& item : core.get_inventory()) {
        dict[String(item.first.c_str())] = item.second;
    }
    return dict;
}

String ExampleClass::get_save_string() const {
    return String::utf8(core.export_save_data().c_str());
}

void ExampleClass::set_save_string(const String &p_data) {
    CharString cs = p_data.utf8();
    core.import_save_data(std::string(cs.get_data(), cs.length()));
}

String ExampleClass::get_sorted_inventory_text() const {
    String result = String::utf8("--- ИНВЕНТАРЬ ---\n");
    const auto& inv = core.get_inventory();
    for (const auto& word : core.get_pool()) {
        auto it = inv.find(word.name);
        if (it != inv.end() && it->second > 0) {
            result += String::utf8(word.name.c_str()) + " (1 / " + String::num_int64(word.rarity) + ") x" + String::num_int64(it->second) + "\n";
        }
    }
    return result;
}

bool ExampleClass::use_heavenly() {
	return core.use_heavenly();
}

bool ExampleClass::use_godlike() {
	return core.use_godlike();
}

int ExampleClass::get_heavenly() const {
	return core.get_heavenly_count();
}

int ExampleClass::get_godlike() const {
	return core.get_godlike_count();
}

double ExampleClass::get_potion_luck() const {
	return core.get_active_potion_luck();
}
