import os
from datetime import datetime

from dotenv import load_dotenv

import lms_utils


def main(lms_token, lms_user_id, lmscord_token):
    current_unix_time = int(datetime.now().timestamp())

    course_ids = lms_utils.get_course_ids(LMS_TOKEN, LMS_USER_ID)
    calendar_events = lms_utils.get_course_events(
        LMS_TOKEN, course_ids, timestart=current_unix_time
    )

    print("Calendar Events:")
    for event in calendar_events:
        print(f"-> {event["name"]}")


if __name__ == "__main__":
    load_dotenv()
    LMS_TOKEN = os.getenv("LMS_TOKEN")
    LMS_USER_ID = os.getenv("LMS_USER_ID")
    LMSCORD_TOKEN = os.getenv("LMSCORD_TOKEN")

    main(LMS_TOKEN, LMS_USER_ID, LMSCORD_TOKEN)
