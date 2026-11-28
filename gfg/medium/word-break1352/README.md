# Word Break Check

![Difficulty](https://img.shields.io/badge/Difficulty-Medium-yellow)

## Problem

You are given a string **s**  and a list **dictionary[]**  of words. Your task is to find if the string s can be formed by concatenating one or more words from the dictionary[].

 **Note** : Any word of dictionary can be taken any number of times and in any order.

 **Examples :** 

```
Input: s = "ilike", dictionary[] = ["i", "like", "gfg"]
Output: true
Explanation: s can be breakdown as "i like".

```

```
Input: s = "ilikegfg", dictionary[] = ["i", "like", "man", "india", "gfg"]
Output: true
Explanation: s can be breakdown as "i like gfg".
```

```
Input: s = "ilikemangoes", dictionary[] = ["i", "like", "man", "india", "gfg"]
Output: false
Explanation: s cannot be formed using dictionary[] words.
```

## Solution

**Language:** JavaScript  
**Runtime:** 0.12 s  
**Memory:** N/A  
**Submitted:** 2026-11-28T14:41:47.684Z  

```js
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
```

---

[View on GeeksforGeeks](https://practice.geeksforgeeks.org/problems/word-break1352/1)