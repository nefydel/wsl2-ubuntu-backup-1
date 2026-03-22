function crypt(data, key) {
	const encrypted = [];
	for (let i = 0; i < data.length; i++) {
		encrypted.push(data.charCodeAt(i) ^ key.charCodeAt(i % key.length));
	}
	return String.fromCharCode(...encrypted);
}

function example() {
	const data = "The sneaky brown fox shuffles around the lazy dog.";
	const key = "This is a secret key.";

	const encrypted = crypt(data, key);
	console.log(`Encrypted: ${encrypted}`);

	const decrypted = crypt(encrypted, key);
	console.log(`Decrypted: ${decrypted}`);
}

if (require.main === module) {
	example();
}
