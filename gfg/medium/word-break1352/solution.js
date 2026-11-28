class Solution {
    wordBreak(s, dictionary) {
        // Build Trie
        const root = {};

        for (const word of dictionary) {
            let node = root;

            for (const ch of word) {
                if (!node[ch]) {
                    node[ch] = {};
                }
                node = node[ch];
            }

            node.isEnd = true;
        }

        const n = s.length;
        const dp = new Array(n + 1).fill(false);
        dp[0] = true;

        // Dynamic Programming with Trie
        for (let i = 0; i < n; i++) {
            if (!dp[i]) continue;

            let node = root;

            for (let j = i; j < n; j++) {
                node = node[s[j]];

                if (!node) break;

                if (node.isEnd) {
                    dp[j + 1] = true;
                }
            }

            if (dp[n]) return true;
        }

        return dp[n];
    }
}