extends Node2D

func _ready() -> void:
	test_plugin_functionality()

func test_plugin_functionality()->void:
	var counter : Counter = Counter.new()
	counter.ticked.connect(_on_tick)
	
	counter.set_count(2)
	counter.tick()
	counter.tick()
	counter.tick()

func _on_tick(count_is_zero: bool):
	if count_is_zero:
		print("THE COUNT IS ZERO.")
	else:
		print("THE COUNT IS NOT ZERO.");
