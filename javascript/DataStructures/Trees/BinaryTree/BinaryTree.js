class BinaryTree {
	static Node = class {
		constructor(value, left = null, right = null) {
			this.value = value;
			this.left = left;
			this.right = right;
		}
	};

	constructor(rootValue = null) {
		this.root = rootValue ? new BinaryTree.Node(rootValue) : null;
	}

	depthFirstListRecursive(node = this.root) {
		if (node === null) return [];

		const leftValues = this.depthFirstListRecursive(node.left);
		const rightValues = this.depthFirstListRecursive(node.right);

		return [node.value, ...leftValues, ...rightValues];
	}

	depthFirstListIterative(node = this.root) {
		if (node === null) return [];

		const result = [];
		const stack = [node];

		while (stack.length > 0) {
			node = stack.pop();

			result.push(node.value);

			if (node.right) stack.push(node.right);
			if (node.left) stack.push(node.left);
		}

		return result;
	}

	breadthFirstList(node = this.root) {
		if (node === null) return [];

		const result = [];
		const queue = [node];

		while (queue.length > 0) {
			node = queue.shift();

			result.push(node.value);

			if (node.left) queue.push(node.left);
			if (node.right) queue.push(node.right);
		}

		return result;
	}

	depthFirstFindRecursive(value, node = this.root) {
		if (node === null) return false;
		if (node.value === value) return value;

		if (this.depthFirstFindRecursive(value, node.left) === value) return value;
		if (this.depthFirstFindRecursive(value, node.right) === value) return value;

		return false;
	}

	depthFirstFindIterative(value, node = this.root) {
		if (node === null) return [];

		const stack = [node];

		while (stack.length > 0) {
			node = stack.pop();

			if (node.value === value) return value;

			if (node.right) stack.push(node.right);
			if (node.left) stack.push(node.left);
		}

		return false;
	}

	breadthFirstFind(value, node = this.root) {
		if (node === null) return [];

		const queue = [node];

		while (queue.length > 0) {
			node = queue.shift();

			if (node.value === value) return value;

			if (node.left) queue.push(node.left);
			if (node.right) queue.push(node.right);
		}

		return false;
	}

	depthFirstSumRecursive(node = this.root) {
		if (node === null) return 0;

		const leftSum = this.depthFirstSumRecursive(node.left);
		const rightSum = this.depthFirstSumRecursive(node.right);

		return node.value + leftSum + rightSum;
	}

	depthFirstSumIterative(node = this.root) {
		if (node === null) return 0;

		const stack = [node];
		let sum = 0;

		while (stack.length > 0) {
			node = stack.pop();

			sum += node.value;

			if (node.right) stack.push(node.right);
			if (node.left) stack.push(node.left);
		}

		return sum;
	}
}

function example() {
	// #region Initialize Tree
	const a = new BinaryTree.Node(3);
	const b = new BinaryTree.Node(11);
	const c = new BinaryTree.Node(4);
	const d = new BinaryTree.Node(4);
	const e = new BinaryTree.Node(2);
	const f = new BinaryTree.Node(1);

	const binaryTree = new BinaryTree();

	binaryTree.root = a;
	a.left = b;
	a.right = c;
	b.left = d;
	b.right = e;
	c.right = f;

	//#endregion

	console.log(binaryTree.depthFirstSumRecursive(c));
	console.log(binaryTree.depthFirstSumIterative(c));

	//     a
	//    / \
	//   b   c
	//  / \   \
	// d   e   f

	// console.log(binaryTree.depthFirstListRecursive());

	// console.log(binaryTree.depthFirstListIterative());

	// console.log(binaryTree.breadthFirstList());

	// console.log(binaryTree.depthFirstFindRecursive("e"));
	// console.log(binaryTree.depthFirstFindRecursive("r"));

	// console.log(binaryTree.depthFirstFindIterative("e"));
	// console.log(binaryTree.depthFirstFindIterative("r"));

	// console.log(binaryTree.breadthFirstFind("e"));
	// console.log(binaryTree.breadthFirstFind("r"));
}

if (require.main === module) {
	example();
}
