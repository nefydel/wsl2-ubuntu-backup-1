from pynput.keyboard import Listener, Key, KeyCode

def on_press(key: Key | KeyCode | None):
	if key is Key:
		print(key)
	elif key is KeyCode:
		print(key.char)

def main() -> None:
	with Listener(on_press=on_press) as listener:
		listener.join()

if (__name__ == "__main__"):
	main()
