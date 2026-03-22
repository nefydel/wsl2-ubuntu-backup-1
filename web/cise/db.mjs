import Database from "better-sqlite3";

const db = new Database("cise.db");

db.prepare(`
	CREATE TABLE IF NOT EXISTS users (
		id INTEGER PRIMARY KEY AUTOINCREMENT,
		username TEXT NOT NULL UNIQUE,
		password TEXT NOT NULL
	)
`).run();

export function addUser(username, password) {
	try {
		db.prepare("INSERT INTO users (username, password) VALUES (?, ?)").run(
			username,
			password,
		);
		return { success: true, errorCode: null };
	} catch (err) {
		return { success: false, errorCode: err.code };
	}
}

export default db;
