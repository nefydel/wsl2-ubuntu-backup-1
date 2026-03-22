const factorial = n => n <= 1 ? 1 : n * factorial(n - 1);

function example() {
	for (let i = 0; i < 10; i++) {
		console.log(`${i}! = ${factorial(i)}`);
	}
}

if (require.main === module) {
	example();
}
