from client import Client

def main():
	client: Client = Client("Mark")
	client.send_message("Hello, from Python!")

if __name__ == "__main__":
	main()
