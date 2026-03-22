import express from "express";
import { addUser } from "./db.mjs";

const app = express();
const PORT = 3000;

app.use(express.static("public"));
app.use(express.urlencoded({ extended: true }));
app.use(express.json());

app.get("/", (_, res) => {
	res.redirect("/auth");
});

app.get("/auth", (_, res) => {
	res.sendFile("auth.html", { root: "./public" });
});

app.post("/auth", (req, res) => {
	const { username, password, action } = req.body;

	if (action === "register") {
		const attempt = addUser(username, password);

		if (attempt.success) {
			return res.redirect("/home");
		}

		if (attempt.errorCode === "SQLITE_CONSTRAINT_UNIQUE") {
			return res.send(`
					<script>
						alert("Username already taken");
						window.location.href = "/auth";
					</script>
				`);
		}

		console.log(attempt.errorCode);
	}
});

app.get("/home", (req, res) => {
	res.sendFile("home.html", { root: "./public" });
});

app.listen(PORT, () => {
	console.log(`🟢 Server running on http://localhost:${PORT}`);
});
