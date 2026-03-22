function main() {
	const prompt = require("prompt-sync")();

	while (true) {
		const operand1 = Number(prompt("Operand: "));
		const operator = prompt("Operand: ").trim();
		const operand2 = Number(prompt("Operand: "));

		if ([operand1, operand2].some(o => !Number.isFinite(o))) {
			console.log("<TypeError> Operands must be numbers.")
			continue;
		}

		if (!["+", "-", "*", "/"].includes(operator)) {
			console.log("<SyntaxError> Operator must be +, -, *, or /.");
			continue
		}

		let result;
		switch (operator) {
			case "+": result = operand1 + operand2; break;
			case "-": result = operand1 - operand2; break;
			case "*": result = operand1 * operand2; break;
			case "/": result = operand1 / operand2; break;
		}

		console.log(`${operand1} ${operator} ${operand2} = ${result}`);
	}
}

if (require.main === module) {
	main();
}
