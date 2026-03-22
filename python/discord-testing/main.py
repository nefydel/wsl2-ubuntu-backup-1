import interactions

bot = interactions.Client(token="MTQ2NjA5MTEyODAyMDQwNjM0Nw.GcD3zq.GctxQJN4C6rGD_Wio1NH5nrdzt2EoCc3dMakbI")

@interactions.listen()
async def on_ready():
    channel = await bot.fetch_channel(1466041743584661640)
    await channel.send("regenerate your token")

def main():
    bot.start()

if __name__ == "__main__":
    main()
