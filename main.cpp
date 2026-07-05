#include <vector>
#include <queue>
#include <iostream>
using namespace std;

class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        // Step 1: Build adjacency list and in-degree array
        vector<vector<int>> adj(numCourses);
        vector<int> inDegree(numCourses, 0);
        
        for (auto& pre : prerequisites) {
            int course = pre[0];
            int prereq = pre[1];
            // Edge: prereq -> course (must finish prereq before course)
            adj[prereq].push_back(course);
            inDegree[course]++;
        }
        
        // Step 2: Initialize queue with all courses having no prerequisites
        queue<int> q;
        for (int i = 0; i < numCourses; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        // Step 3: Process courses in topological order
        int coursesCompleted = 0;
        
        while (!q.empty()) {
            int current = q.front();
            q.pop();
            coursesCompleted++;
            
            // "Remove" this course, decrement in-degree of its dependents
            for (int next : adj[current]) {
                inDegree[next]--;
                if (inDegree[next] == 0) {
                    q.push(next);
                }
            }
        }
        
        // Step 4: If we completed all courses, no cycle exists
        return coursesCompleted == numCourses;
    }
};

int main() {
    Solution sol;

    vector<vector<int>> prereq1 = {{1, 0}};
    cout << boolalpha << sol.canFinish(2, prereq1) << endl; // true

    vector<vector<int>> prereq2 = {{1, 0}, {0, 1}};
    cout << boolalpha << sol.canFinish(2, prereq2) << endl; // false

    return 0;
}