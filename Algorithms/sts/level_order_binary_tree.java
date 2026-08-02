import java.util.*;

class TreeNode {

    int val;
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

class level_order_binary_tree {

    public static void main(String args[]) {
        Scanner sc = new Scanner(System.in);
        String[] s = sc.nextLine().trim().split("\\s+");

        TreeNode root = new TreeNode(Integer.parseInt(s[0]));

        Queue<TreeNode> q = new LinkedList<>();
        q.add(root);
        int i = 1;
        while (!q.isEmpty() && i < s.length) {
            TreeNode node = q.poll();
            if (!s[i].equals("null")) {
                node.left = new TreeNode(Integer.parseInt(s[i]));
                q.add(node.left);
            }
            i++;
            if (i < s.length && !s[i].equals("null")) {
                node.right = new TreeNode(Integer.parseInt(s[i]));
                q.add(node.right);
            }
            i++;
        }
        Stack<TreeNode> stk = new Stack<>();
        TreeNode cur = root;
        while (!stk.isEmpty() || cur != null) {
            while (cur != null) {
                stk.push(cur);
                cur = cur.left;
            }
            cur = stk.pop();
            System.out.println(cur.val);
            cur = cur.right;
        }
        Queue<TreeNode> q2 = new LinkedList<>();
        q2.add(root);
        // System.out.println("root-> " + root.val);
        ArrayList<ArrayList<TreeNode>> a = new ArrayList<>();
        while (!q2.isEmpty()) {
            int sz = q2.size();
            ArrayList<TreeNode> cur_level = new ArrayList<>();
            while (sz-- > 0) {
                TreeNode node = q2.poll();
                cur_level.add(node);
                if (node.left != null) {
                    q2.add(node.left);
                }
                if (node.right != null) {
                    q2.add(node.right);
                }
            }
            a.add(cur_level);
        }
        System.out.println();
        for (ArrayList<TreeNode> vec : a) {
            for (TreeNode x : vec) {
                System.out.print(x.val + " ");
            }
            System.out.println();
        }
    }
}
