class Solution {
public:
    long long modPow(long long base, long long exp, long long mod) {
        if (exp == 0)
            return 1;

        long long half = modPow(base, exp / 2, mod);
        long long ans = (half * half) % mod;

        if (exp & 1) {
            ans = (ans * base) % mod;
        }

        return ans;
    }
    long long computeHash(vector<int>& arr) {
        const int p = 31;
        const int m = 1e9 + 9;
        long long hashVal = 0;
        long long pPow = 1;
        for (auto& it : arr) {
            hashVal = (hashVal + it * pPow) % m;
            pPow = (p * pPow) % m;
        }
        return hashVal;
    }
    bool can(int len, vector<int>& nums) {
        const long long p = 31;
        const long long mod = 1e9 + 9;

        unordered_map<long long, int> mp;

        vector<int> arr(nums.begin(), nums.begin() + len);

        long long hashVal = computeHash(arr);
        mp[hashVal]++;

        long long invP = modPow(p, mod - 2, mod);
        long long pPow = modPow(p, len - 1, mod);
        for (int i = len; i < nums.size(); i++) {
            int outgoing = nums[i - len];
            int incoming = nums[i];

            hashVal = (hashVal - outgoing + mod) % mod;
            hashVal = (hashVal * invP) % mod;
            hashVal = (hashVal + incoming * pPow) % mod;
            mp[hashVal]++;
        }
        for (auto& it : mp) {
            if (it.second == 1)
                return true;
        }

        return false;
    }
    int smallestUniqueSubarray(vector<int>& nums) {
        int low = 1;
        int high = nums.size();

        while (low < high) {
            int mid = low + (high - low) / 2;

            if (can(mid, nums)) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }
        return low;
    }
};