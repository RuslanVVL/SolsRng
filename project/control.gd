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

func update_ui() -> void:
	$VBoxContainer/RollsLabel.text = "Бросков: " + str(rng.get_rolls())
	if rng.get_potion_luck() > 0:
		$VBoxContainer/RollsLabel.text += " [ЗЕЛЬЕ АКТИВНО!]"
	
	$InventoryPanel/InventoryLabel.text = rng.get_sorted_inventory_text()
	$PotionsPanel/VBoxContainer/UseHeavenlyButton.text = "Heavenly (+150k): " + str(rng.get_heavenly())
	$PotionsPanel/VBoxContainer/UseGodlikeButton.text = "Godlike (+400k): " + str(rng.get_godlike())

func _on_roll_button_pressed() -> void:
	if is_rolling:
		return
	
	is_rolling = true
	$VBoxContainer/RollButton.disabled = true
	
	if not $VBoxContainer/QuickRollButton.button_pressed:
		var delay = 0.04
		for i in range(10):
			$VBoxContainer/ResultLabel.text = rng.get_preview_word()
			await get_tree().create_timer(delay).timeout
			delay += 0.025
	
	var final_word = rng.roll_word()
	$VBoxContainer/ResultLabel.text = final_word
	
	var file = FileAccess.open("user://save.txt", FileAccess.WRITE)
	file.store_string(rng.get_save_string())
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
	if rng.use_heavenly():
		$PotionsPanel.visible = false
		update_ui()

func _on_use_godlike_button_pressed() -> void:
	if rng.use_godlike():
		$PotionsPanel.visible = false
		update_ui()
