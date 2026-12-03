extends Control

var rng = ExampleClass.new()
var is_rolling = false

func _ready() -> void:
	if FileAccess.file_exists("user://save.txt"):
		var file = FileAccess.open("user://save.txt", FileAccess.READ)
		rng.set_save_string(file.get_as_text())
	$InventoryBg.visible = false
	$InventoryPanel.visible = false
	$PotionsPanel.visible = false
	update_ui()

func save_now() -> void:
	var file = FileAccess.open("user://save.txt", FileAccess.WRITE)
	file.store_string(rng.get_save_string())

func update_ui() -> void:
	var h_inv = rng.get_heavenly()
	var g_inv = rng.get_godlike()
	var h_act = rng.get_heavenly_active()
	var g_act = rng.get_godlike_active()
	
	var rolls_str = "Бросков: " + str(rng.get_rolls())
	if h_act > 0 or g_act > 0:
		rolls_str += "\n[H: " + str(h_act) + " | G: " + str(g_act) + "]"
	$VBoxContainer/RollsLabel.text = rolls_str
	
	$InventoryPanel/InventoryLabel.text = rng.get_colored_inventory_text().replace("_", " ")
	
	$PotionsPanel/VBoxContainer/UseHeavenlyButton.text = "Heavenly (+150k): " + str(h_inv)
	$PotionsPanel/VBoxContainer/UseGodlikeButton.text = "Godlike (+400k): " + str(g_inv)

func _on_roll_button_pressed() -> void:
	if is_rolling:
		return
	
	is_rolling = true
	$VBoxContainer/RollButton.disabled = true
	
	if not $VBoxContainer/QuickRollButton.button_pressed:
		var delay = 0.04
		for i in range(10):
			var prev_word = rng.get_preview_word()
			$VBoxContainer/ResultLabel.text = prev_word.replace("_", " ")
			$VBoxContainer/ResultLabel.add_theme_color_override("font_color", Color(rng.get_aura_color(prev_word)))
			await get_tree().create_timer(delay).timeout
			delay += 0.025
	
	var final_word = rng.roll_word()
	$VBoxContainer/ResultLabel.text = final_word.replace("_", " ")
	$VBoxContainer/ResultLabel.add_theme_color_override("font_color", Color(rng.get_aura_color(final_word)))
	
	save_now()
	update_ui()
	
	is_rolling = false
	$VBoxContainer/RollButton.disabled = false
	
	if $VBoxContainer/AutoRollButton.button_pressed:
		await get_tree().create_timer(0.15).timeout
		if $VBoxContainer/AutoRollButton.button_pressed and not is_rolling:
			_on_roll_button_pressed()

func _on_auto_roll_button_toggled(toggled_on: bool) -> void:
	if toggled_on and not is_rolling:
		_on_roll_button_pressed()

func _on_open_inv_button_pressed() -> void:
	update_ui()
	$InventoryBg.visible = true
	$InventoryPanel.visible = true

func _on_close_inv_button_pressed() -> void:
	$InventoryBg.visible = false
	$InventoryPanel.visible = false

func _on_open_potions_button_pressed() -> void:
	update_ui()
	$PotionsPanel.visible = true

func _on_close_potions_button_pressed() -> void:
	$PotionsPanel.visible = false

func _on_use_heavenly_button_pressed() -> void:
	if rng.use_heavenly(1):
		save_now()
		update_ui()

func _on_use_godlike_button_pressed() -> void:
	if rng.use_godlike(1):
		save_now()
		update_ui()

func _on_use_all_heavenly_button_pressed() -> void:
	if rng.use_heavenly(rng.get_heavenly()):
		save_now()
		update_ui()

func _on_use_all_godlike_button_pressed() -> void:
	if rng.use_godlike(rng.get_godlike()):
		save_now()
		update_ui()
