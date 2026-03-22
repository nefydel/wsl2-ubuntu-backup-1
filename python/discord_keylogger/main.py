import os

import dotenv
import interactions

dotenv.load_dotenv()


@interactions.slash_command(
    "whoisowner",
    description="get the name of the owner of the server",
    scopes=[1021633562463715379],
)
async def whoisowner(ctx: interactions.SlashContext):
    owner = ctx.guild.get_owner()
    await ctx.send(f"owner: {owner}")


def main():
    bot = interactions.Client(
        intents=interactions.Intents.DEFAULT | interactions.Intents.GUILD_MEMBERS,
        debug_scope=1021633562463715379,
    )

    @bot.listen()
    async def on_ready():
        print("<Keylogger> ready!")

    bot.start(os.getenv("TOKEN"))


if __name__ == "__main__":
    main()
