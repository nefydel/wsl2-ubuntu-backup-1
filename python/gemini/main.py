import os
import dotenv
from google import genai
from google.genai import types

dotenv.load_dotenv()

client = genai.Client(api_key=os.environ["GEMINI_API_KEY"])
chat = client.chats.create(model="gemini-3.1-flash-lite-preview",
                           config=types.GenerateContentConfig(
                               system_instruction="You are a pedantic redditor."
                           ))

while True:
    message = input("You: ")
    response = chat.send_message(message)
    print("Gemini:", response.text)
