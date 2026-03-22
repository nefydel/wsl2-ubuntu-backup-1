import requests


def get_course_ids(lms_token, lms_user_id) -> list[int]:
  courses_endpoint = f"https://162.0.228.52/webservice/rest/server.php?wstoken={lms_token}&wsfunction=core_enrol_get_users_courses&moodlewsrestformat=json&userid={lms_user_id}"
  courses = requests.get(courses_endpoint).json()
  
  course_ids = set()
  for course in courses:
    course_ids.add(course["id"])

  return course_ids

def get_course_events(lms_token, course_ids, timestart=0, timeend=2147483647) -> list[dict]:
  calendar_endpoint = f"https://162.0.228.52/webservice/rest/server.php?wstoken={lms_token}&wsfunction=core_calendar_get_calendar_events&moodlewsrestformat=json&options[timestart]={timestart}&options[timeend]={timeend}"
  course_id_parameters = set()
  
  for i, id in enumerate(course_ids):
    course_id_parameters.add(f"&events[courseids][{i}]={id}")

  calendar_endpoint_parameterized = calendar_endpoint + "".join(course_id_parameters)
  print(calendar_endpoint_parameterized)

  response = requests.get(calendar_endpoint_parameterized).json()
  calendar_events = response.get("events", [])

  return calendar_events
