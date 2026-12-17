class Solution {
public:

    bool SearchRow(vector<vector<int>>& matrix, int target, int row) {

        int start = 0;
        int end = matrix[0].size() - 1;

        while(start <= end) {

            int mid = (start + end) / 2;

            if(matrix[row][mid] == target) {
                return true;
            }
            else if(matrix[row][mid] < target) {
                start = mid + 1;
            }
            else {
                end = mid - 1;
            }
        }

        return false;
    }

    bool searchMatrix(vector<vector<int>>& matrix, int target) {

        int m = matrix.size();        // rows
        int n = matrix[0].size();     // columns

        int startrow = 0;
        int endrow = m - 1;

        while(startrow <= endrow) {

            int midrow = (startrow + endrow) / 2;

            // Target lies inside this row
            if(target >= matrix[midrow][0] &&
               target <= matrix[midrow][n-1]) {

                return SearchRow(matrix, target, midrow);
            }

            // Target is smaller → move upward
            else if(target < matrix[midrow][0]) {
                endrow = midrow - 1;
            }

            // Target is larger → move downward
            else {
                startrow = midrow + 1;
            }
        }

        return false;
    }
};