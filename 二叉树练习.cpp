#include<iostream>
#include<stack>
#include<queue>
#include<vector>
using namespace std;

//一、二叉树节点定义
struct TreeNode {
	int val;
	TreeNode* left;
	TreeNode* right;
	TreeNode(int v) : val(v), left(nullptr), right(nullptr) {};
};

//二、递归DFS遍历（Depth-First Search 深度优先搜索 一条路遍历到底）
//递归前序：根->左->右
void preOrderRecur(TreeNode* root) {
	if (root == nullptr) {
		return;
	}
	cout << root->val << " ";
	preOrderRecur(root->left);
	preOrderRecur(root->right);
}
//递归中序：左->根->右
void inOrderRecur(TreeNode* root) {
	if (root == nullptr) {
		return;
	}
	inOrderRecur(root->left);
	cout << root->val << " ";
	inOrderRecur(root->right);
}
//递归后序：左->右->根
void postOrderRecur(TreeNode* root) {
	if (root == nullptr) {
		return;
	}
	postOrderRecur(root->left);
	postOrderRecur(root->right);
	cout << root->val << " ";
}

//三、迭代遍历
//栈迭代前序
void preOrderIter(TreeNode* root) {
	if (root == nullptr)return;
	stack<TreeNode*> st;
	st.push(root);
	while (!st.empty()) {
		TreeNode* cur = st.top();
		st.pop();
		cout << cur->val << " ";
		//右孩子先入栈，左后入，出栈顺序才是左先右后
		if (cur->right) {
			st.push(cur->right);
		}
		if (cur->left) {
			st.push(cur->left);
		}
	}
}
//栈迭代中序
void inOrderIter(TreeNode* root) {
	stack<TreeNode*> st;
	TreeNode* cur = root;
	while (cur != nullptr || !st.empty()) {//当左侧遍历完时，cur指向root右子树时，st为空，故判断条件不同
		//遍历到最左边
		while (cur != nullptr) {
			st.push(cur);
			cur = cur->left;
		}
		cur = st.top();
		st.pop();
		cout << cur->val << " ";
		//处理右子树
		cur = cur->right;
	}
}
//双栈迭代后序
void postOrderIter(TreeNode* root) {
	if (root == nullptr) {
		return;
	}
	stack<TreeNode*> st1, st2;
	st1.push(root);
	while (!st1.empty()) {
		TreeNode* cur = st1.top();
		st1.pop();
		st2.push(cur);
		if (cur->left) {
			st1.push(cur->left);
		}
		if (cur->right) {
			st1.push(cur->right);
		}
	}
	while (!st2.empty()) {
		cout << st2.top()->val << " ";
		st2.pop();
	}
}
//队列层序BFS(广度优先)
void levelOrder(TreeNode* root) {
	if (root == nullptr) {
		return;
	}
	queue<TreeNode*> q;
	q.push(root);
	while (!q.empty()) {
		TreeNode* cur = q.front();
		q.pop();
		cout << cur->val << " ";
		if (cur->left) {
			q.push(cur->left);
		}
		if (cur->right) {
			q.push(cur->right);
		}
	}
}
//统计二叉树节点总数
int countNode(TreeNode* root) {
	if (root == nullptr)return 0;
	int leftCnt = countNode(root->left);
	int rightCnt = countNode(root->right);
	return leftCnt + rightCnt + 1;
}
//求二叉树最大深度(root为第1层)
int maxDepth(TreeNode* root) {
	if (root == nullptr)return 0;
	int leftCnt = maxDepth(root->left);
	int rightCnt = maxDepth(root->right);
	return max(leftCnt , rightCnt) + 1;
}
//释放二叉树内存
void deleteTree(TreeNode* root) {
	if (root == nullptr)return;
	deleteTree(root->left);
	deleteTree(root->right);
	delete root;
}

int main() {
	/*
	*		手动构造二叉树
	*			1
	*		  /   \
	*		 2     3
	*		/ \     \
	*	   4   5     6  
	*/
	TreeNode* root = new TreeNode(1);
	root->left = new TreeNode(2);
	root->left->left = new TreeNode(4);
	root->left->right = new TreeNode(5);
	root->right = new TreeNode(3);
	root->right->right = new TreeNode(6);

	cout << "========递归DNF遍历========" << endl;
	cout << "递归前序：";	//1 2 4 5 3 6
	preOrderRecur(root); cout << endl;
	cout << "递归中序：";	//4 2 5 1 3 6
	inOrderRecur(root); cout << endl;
	cout << "递归后序：";	//4 5 2 6 3 1
	postOrderRecur(root); cout << endl;

	cout << "========迭代栈DNF遍历========" << endl;
	cout << "迭代前序：";	//1 2 4 5 3 6
	preOrderIter(root); cout << endl;
	cout << "迭代中序：";	//4 2 5 1 3 6
	inOrderIter(root); cout << endl;
	cout << "迭代后序：";	//4 5 2 6 3 1
	postOrderIter(root); cout << endl;

	cout << "========队列层序BFS========" << endl;
	cout << "层序遍历：";	//1 2 3 4 5 6
	levelOrder(root); cout << endl;

	cout << "========统计与深度========" << endl;
	cout << "二叉树总节点数：";
	cout << countNode(root) << endl;
	cout << "二叉树最大深度：";
	cout << maxDepth(root) << endl;

	system("pause");

	return 0;
}