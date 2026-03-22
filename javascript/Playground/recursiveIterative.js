//#region Factorial
// function factorialRecursive(n) {
// 	if (n <= 1) return 1;
// 	return n * factorialRecursive(n - 1);
// }

// function factorialIterative(n) {
// 	if (n <= 1) return 1;

// 	let factorial = 1;
// 	for (let i = 2; i <= n; i++) factorial *= i;

// 	return factorial;
// }

// console.log(factorialRecursive(10));
// console.log(factorialIterative(10));
//#endregion

//#region Sum 1 to n
// function sumOneToNRecursive(n) {
// 	if (n === 1) return 1;
// 	return n + sumOneToNRecursive(n - 1);
// }

// function sumOneToNIterative(n) {
// 	if (n <= 1) return n;

// 	let sum = 0;
// 	for (let i = 1; i <= n; i++) sum += i;
// 	return sum;
// }

// // This assumes n >= 1
// console.log(sumOneToNRecursive(10));
// console.log(sumOneToNIterative(10));
//#endregion

//#region String Reverse
// function stringReverseRecursive(s) {
// 	if (s.length <= 1) return s;
// 	return s[s.length - 1] + stringReverseRecursive(s.substring(0, s.length - 1));
// }

// function stringReverseIterative(s) {
// 	if (s.length <= 1) return s;

// 	let reversed = "";
// 	for (let i = s.length - 1; i >= 0; i--) reversed += s[i];

// 	return reversed;
// }

// console.log(stringReverseRecursive("Hello, world."));
// console.log(stringReverseIterative("Hello, world."));
//#endregion

