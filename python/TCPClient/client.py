import socket, json

class Client:
	def __init__(self, username: str, ip: str = "127.0.0.1", port: int = 8888):
		self.username = username
		self.ip = ip
		self.port = port

	def send_message(self, message: str):
		with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as client:
			client.connect((self.ip, self.port))
			data = {"Username": self.username, "Message": message}
			json_data = json.dumps(data) + "\n"
			client.sendall(json_data.encode('utf-8'))
