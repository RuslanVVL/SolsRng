#pragma once

#include "godot_cpp/variant/packed_string_array.hpp"
#include "godot_cpp/variant/dictionary.hpp"
#include "sols_core.hpp"
#include "godot_cpp/classes/ref_counted.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/variant.hpp"

using namespace godot;

class ExampleClass : public RefCounted {
	GDCLASS(ExampleClass, RefCounted)

private:
	SolsCore core;

protected:
	static void _bind_methods();

public:
	ExampleClass() = default;
	~ExampleClass() override = default;

	void print_type(const Variant &p_variant) const;
	String roll_word();
	int get_rolls() const;

	String get_preview_word();
	Dictionary get_inventory_dict() const;
	String get_save_string() const;
	void set_save_string(const String &p_data);
	String get_sorted_inventory_text() const;

	bool use_heavenly(int p_amount);
	bool use_godlike(int p_amount);
	int get_heavenly() const;
	int get_godlike() const;
	int get_heavenly_active() const;
	int get_godlike_active() const;

	String get_aura_color(const String &p_name) const;

	String get_colored_inventory_text() const;

	double get_roll_speed() const;
	bool craft_or_equip_gear(const String &p_name);
	String get_equipped_gear() const;
	String get_gear_info(const String &p_name) const;
	PackedStringArray get_gear_names() const;
};
