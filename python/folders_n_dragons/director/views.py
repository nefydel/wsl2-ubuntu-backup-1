from discord import ui, ButtonStyle, Interaction, Embed
from asyncio import sleep
from random import randint

# === Player Overwrite View === #
class ConfirmOverwrite(ui.View):
    def __init__(self, user_id):
        super().__init__(timeout=30)
        self.user_id = user_id
        self.confirmed = False

    @ui.button(label="Confirm", style=ButtonStyle.green)
    async def confirm(self, interaction: Interaction, button: ui.Button):
        confirm_embed = Embed(title="Where am I? 😵‍💫", description=f"`{interaction.user.display_name}` chose to **overwrite** their memories.", color=0x0000ff)
        await interaction.response.send_message(embed=confirm_embed, ephemeral=True)
        self.confirmed = True
        self.stop()
    
    @ui.button(label="Uhhh... Nevermind!", style=ButtonStyle.red)
    async def cancel(self, interaction: Interaction, button: ui.Button):
        confirm_embed = Embed(title="Where am I? 😵‍💫", description=f"`{interaction.user.display_name}` chose to **overwrite** their memories.", color=0x0000ff)
        cancel_embed = Embed(title="I'm still here. 🥹", description=f"`{interaction.user.display_name}` chose to **keep** their memories.", color=0x888888)
        cancel_embed_jk = Embed(title="Just kidding! 😅", description=f"`{interaction.user.display_name}` chose to **keep** their memories.", color=0x888888)

        if randint(1, 100) <= 10:
            await interaction.response.send_message(embed=confirm_embed, ephemeral=False)
            await sleep(3)
            await interaction.followup.send(embed=cancel_embed_jk, ephemeral=True)
        else:
            await interaction.response.send_message(embed=cancel_embed, ephemeral=True)
        
        self.stop()