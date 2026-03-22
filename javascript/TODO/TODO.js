class TodoList {
	static Task = class {
		#name;
		#description;
		#done;

		constructor(name, description, done=false) {
			this.#name = name;
			this.#description = description;
			this.#done = done;
		}

		get name() {
			return this.#name;
		}

		get description() {
			return this.#description;
		}

		get done() {
			return this.#done;
		}

		set done(done) {
			this.#done = done;
		}
	}

	#tasks;
	#size;

	constructor() {
		this.#tasks = new Map();
		this.#size = 0;
	}

	get tasks() {
		return this.#tasks;
	}

	get size() {
		return this.#size;
	}

	add(name, description, done=false) {
		this.#tasks.set(name, new TodoList.Task(name, description, done));
		this.#size++;
	}

	get(name) {
		return this.#tasks.get(name);
	}

	set(name, done=true) {
		this.#tasks.get(name).done = done;
	}

	remove(name) {
		this.#tasks.delete(name);
		this.#size--;
	}

	getDescription(name) {
		return this.#tasks.get(name).description;
	}

	getDone(name) {
		return this.#tasks.get(name).done;
	}

	get size() {
		return this.#size;
	}

	toStringTask(name) {
		const task = this.get(name);
		return `[${task.done ? "X" : ""}] ${name}: "${task.description}"\n`
	}

	toString() {
		let todoList = "";

		for (let [name, task] of this.#tasks)
			todoList += `[${task.done ? "X" : ""}] ${name}: "${task.description}"\n`;

		return todoList;
	}
}

function main() {
	const prompt = require("prompt-sync")();

	const todoList = new TodoList();

	function help() {
		return `
add <name>, <description>, [done=false] - Add a new task. Marked as undone by default.
remove <name> - Remove an existing task.
mark <name>, [done=true] - Mark an existong task. Marked as done by default.
list - list all tasks.
help - displays this command list.
exit - exit program.`;
	}

	console.log(help());

	while (true) {
		let input = prompt(">> ").trim().toLowerCase();

		command = input.match(/"([^"]*)"|\S+/g)
			.map(s => s.replace(/^"|"$/g, ''));

		switch (command[0]) {
			case "add":
				todoList.add(command[1], command[2], command[3] === "true");
				console.log(todoList.toStringTask(command[1]));
				break;
			case "remove":
				todoList.remove(command[1]);
				break;
			case "mark":
				todoList.set(command[1], command[2] === "true");
				break;
			case "list":
				console.log(todoList.toString());
				break;
			case "help":
				console.log(help());
				break;
			case "exit":
				process.exit(0);
			default:
				console.log("[ERROR] Invalid command. Try again.");
		}
	}
}

if (require.main === module) {
    main();
}
