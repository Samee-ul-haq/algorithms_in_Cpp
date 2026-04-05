#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Structure to represent a job
struct Job {
    int id; // Not strictly needed for logic, but good for identification
    int deadline;
    int profit;
};

// Custom comparator for sorting jobs by profit in descending order
bool compareJobs(const Job& a, const Job& b) {
    return a.profit > b.profit;
}

pair<int, int> jobSequencing(vector<Job>& jobs) {
    // Sort jobs by profit in descending order
    sort(jobs.begin(), jobs.end(), compareJobs);

    int maxDeadline = 0;
    for (const auto& job : jobs) {
        if (job.deadline > maxDeadline) {
            maxDeadline = job.deadline;
        }
    }

    // Create a boolean array to keep track of occupied time slots
    // Size is maxDeadline + 1 because deadlines can be 1-indexed
    vector<bool> slot(maxDeadline + 1, false); 

    int totalProfit = 0;
    int scheduledJobsCount = 0;

    // Iterate through sorted jobs and try to schedule them
    for (const auto& job : jobs) {
        // Try to place the job in the latest possible free slot before its deadline
        for (int i = job.deadline; i >= 1; --i) { 
            if (!slot[i]) {
                slot[i] = true; // Mark slot as occupied
                totalProfit += job.profit;
                scheduledJobsCount++;
                break; // Move to the next job
            }
        }
    }
    return {scheduledJobsCount, totalProfit};
}

int main() {
    vector<Job> jobs = {
        {1, 2, 100},
        {2, 1, 19},
        {3, 2, 27},
        {4, 1, 25},
        {5, 3, 15}
    };

    pair<int, int> result = jobSequencing(jobs);
    cout << "Number of scheduled jobs: " << result.first << endl;
    cout << "Maximum profit: " << result.second << std::endl;

    return 0;
}