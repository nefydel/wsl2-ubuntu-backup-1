import bcrypt from "bcrypt";
import sqlite from "better-sqlite3";
import readlineSync from "readline-sync";

const db = new sqlite("auth.db");
db.prepare(`
	CREATE TABLE IF NOT EXISTS users (
		id INTEGER PRIMARY KEY AUTOINCREMENT,
		username TEXT NOT NULL UNIQUE,
		password TEXT NOT NULL
	)
`).run();

while (true) {
	const operation = readlineSync.question("Operation ([1] Register / [2] Login): ")

	if (operation === "1") {
		while (true) {
			const username = readlineSync.question("Username: ");
			const password = readlineSync.question("Password: ");

			const hashedPassword = await bcrypt.hash(password, 10);

			try {
				db.prepare(`INSERT INTO users (username, password) VALUES (?, ?)`).run(
					username,
					hashedPassword,
				);
				console.log(`📝 User ${username} saved to database.`);
				break;
			} catch (err) {
				if (err.code === "SQLITE_CONSTRAINT_UNIQUE") {
					console.log(`The username "${username}" is already taken.`);
					continue;
				}

				console.log(err.message);
		}}
	} else if (operation === "2") {
		console.log(`
		/--------------------\\
			LOGIN
		\\--------------------/
		`);

		while (true) {
			const username = readlineSync.question("Username: ");
			const isUserValid = !!db.prepare("SELECT username FROM users WHERE username = ?").get(username);

			if (!isUserValid) {
				console.log(`Username ${username} not found.`);
				continue;
			}

			const password = readlineSync.question("Password: ");
			const hashedPassword = db.prepare("SELECT password FROM users WHERE username = ?").get(username).password;

			const isValidPassword = await bcrypt.compare(password, hashedPassword);

			if (!isValidPassword) {
				console.log("Incorrect password.");
				continue;
			}

			console.log("🎯 Logged in successfully.")
			break;
		}
	}
}
