from pprint import pprint
from requests import get, Response
from bs4 import BeautifulSoup, ResultSet, Tag


def main() -> None:
    response: Response = get("https://reflourished.fandom.com/wiki/Plants")
    if response.status_code != 200:
        raise Exception("Response:", response.status_code)

    page: BeautifulSoup = BeautifulSoup(response.text, "html.parser")

    plants: ResultSet[Tag] = page.select(
        "tbody:nth-child(1) > tr:nth-child(5) > td:nth-child(1) > a:nth-child(1)"
    )

    recharges: ResultSet[Tag] = page.select(
        "tbody:nth-child(1) > tr:nth-child(5) > td:nth-child(3)"
    )

    plant_recharges: dict[str, float] = {}
    for plant, recharge in zip(plants, recharges):
        if plant.find():
            continue

        try:
            float(recharge.contents[-1].get_text().strip())
        except ValueError:
            continue

        plant_recharges[plant.text] = float(recharge.contents[-1].get_text().strip())

    sorted_plant_recharges = sorted(
        plant_recharges.items(), key=lambda kv: (kv[1], kv[0])
    )

    pprint(sorted_plant_recharges)


if __name__ == "__main__":
    main()
