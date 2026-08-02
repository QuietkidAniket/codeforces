import java.util.*;

class TreeNode {

    int val = 0;
    TreeNode left, right;

    TreeNode(int val) {
        this.val = val;
        left = right = null;
    }

    TreeNode(int val, TreeNode l, TreeNode r) {
        this.val = val;
        left = l;
        right = r;
    }
}

class Main {

    public void recoverTree(TreeNode root) {
        Stack<TreeNode> stk = new Stack<>();
        TreeNode cur = root,
            prev = null;
        TreeNode swap[] = new TreeNode[2];
        while (!stk.isEmpty() || cur != null) {
            while (cur != null) {
                stk.push(cur);
                cur = cur.left;
            }

            cur = stk.pop();
            // print cur.val

            if (prev != null && prev.val > cur.val) {
                if (swap[0] == null) {
                    swap[0] = prev;
                    swap[1] = cur;
                } else{
                    swap[1] = cur;
                    break;
                }
            }
            prev = cur;
            cur = cur.right;
        }
        int t = swap[0].val;
        swap[0].val = swap[1].val;
        swap[1].val = t;
    }
}
