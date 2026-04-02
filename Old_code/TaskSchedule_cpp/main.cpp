#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

#include "task_simulator.h"

// global states
static int N, K, M;
static std::vector<int> process_current_task;  // -1 if idle

static int used_gpu = 0, used_mem = 0;
static double total_objective = 0.0;
static int cnt_completed_tasks = 0;
static int global_time = 0;

static std::unordered_map<int, task_info> task_db;
static std::unordered_map<int, int> task_current_process;
static std::unordered_map<int, int> task_total_checkpoints;
static std::unordered_map<int, int> task_completed_checkpoints;
static std::unordered_map<int, int> task_arrive_time;
static std::unordered_map<int, int> task_expected_next_event_time;
static std::unordered_map<int, bool> task_has_arrived;

// Event priority queue
struct EventWrapper {
    int time;
    event_info ev;
    bool operator>(const EventWrapper& other) const {
        if (time != other.time) return time > other.time;
        if (ev.event_type != other.ev.event_type)
            return ev.event_type > other.ev.event_type;
        return ev.task_id > other.ev.task_id;
    }
};
static std::priority_queue<EventWrapper, std::vector<EventWrapper>, std::greater<EventWrapper>> event_queue;

// resource management
void allocate_resources(const task_info& t) {
    used_gpu += t.gpu_demand;
    used_mem += t.memory_demand;
    if (used_gpu > K || used_mem > M) {
        std::cout << "Score: 0.0\n";
        std::cerr << "Error: Resource overflow when allocating task " << t.task_id << "\n";
        exit(0);
    }
}

void deallocate_resources(const task_info& t) {
    used_gpu -= t.gpu_demand;
    used_mem -= t.memory_demand;
    assert(used_gpu >= 0 && used_mem >= 0);
}

// main API implementations
void Schedule(int task_id, int process_id) {
    // std::cerr << "Scheduling task " << task_id << " on process " << process_id << " at time " << global_time << "\n";
    // need valid process and task
    if (process_id < 0 || process_id >= N) {
        std::cout << "Score: 0.0\n";
        std::cerr << "Error: Invalid process ID " << process_id << "\n";
        exit(0);
    }
    if (task_db.count(task_id) == 0) {
        std::cout << "Score: 0.0\n";
        std::cerr << "Error: Invalid task ID " << task_id << "\n";
        exit(0);
    }
    if (!task_has_arrived[task_id] || global_time < task_arrive_time[task_id]) {
        std::cout << "Score: 0.0\n";
        std::cerr << "Error: Task " << task_id << " has not arrived yet." << "\n";
        exit(0);
    }
    if (task_current_process.count(task_id) && task_current_process[task_id] != -1) {
        std::cout << "Score: 0.0\n";
        std::cerr << "Error: Task " << task_id << " is already running on another process.\n";
        exit(0);
    }
    const auto& t = task_db.at(task_id);

    // deal with preemption
    int old_task_id = process_current_task[process_id];
    if (old_task_id != -1) {
        deallocate_resources(task_db.at(old_task_id));
        process_current_task[process_id] = -1;
        task_current_process[old_task_id] = -1;
    }

    allocate_resources(t);
    process_current_task[process_id] = task_id;
    task_current_process[task_id] = process_id;

    // allocate next event
    int event_time = global_time + t.per_checkpoint_time;
    task_expected_next_event_time[task_id] = event_time;

    event_info ev;
    ev.process_id = process_id;
    ev.task_id = task_id;
    ev.event_type = (task_completed_checkpoints[task_id] + 1 == task_total_checkpoints[task_id]) ? 2 : 1;
    event_queue.push({event_time, ev});
}

void reSchedule(int task_id, int process_id) {
    assert(process_current_task[process_id] == task_id);
    const auto& t = task_db.at(task_id);

    // allocate next event
    int event_time = global_time + t.per_checkpoint_time;
    task_expected_next_event_time[task_id] = event_time;

    event_info ev;
    ev.process_id = process_id;
    ev.task_id = task_id;
    ev.event_type = (task_completed_checkpoints[task_id] + 1 == task_total_checkpoints[task_id]) ? 2 : 1;
    event_queue.push({event_time, ev});
}

void Appoint(int appoint_time) {
    // std::cerr << "Appointing at time " << appoint_time << "\n";
    // need to be in the future
    if (appoint_time < global_time) {
        std::cout << "Score: 0.0\n";
        std::cerr << "Error: Appoint time must be in the future.\n";
        exit(0);
    }
    event_info ev{};
    ev.event_type = 4;
    ev.process_id = -1;
    ev.task_id = -1;
    event_queue.push({appoint_time, ev});
}

// add a new task
void add_task(int arrival_time, const task_info& t, int total_checkpoints) {
    task_db[t.task_id] = t;
    task_total_checkpoints[t.task_id] = total_checkpoints;
    task_completed_checkpoints[t.task_id] = 0;
    task_arrive_time[t.task_id] = arrival_time;
    task_has_arrived[t.task_id] = false;

    event_info ev{};
    ev.event_type = 3;
    ev.task = t;
    ev.process_id = -1;
    ev.task_id = t.task_id;
    event_queue.push({arrival_time, ev});
}

// main simulation loop
void run_simulation() {
    while (!event_queue.empty()) {
        global_time = event_queue.top().time;

        // collect all events at this time
        std::vector<event_info> batch;
        while (!event_queue.empty() && event_queue.top().time == global_time) {
            batch.push_back(event_queue.top().ev);
            event_queue.pop();
        }

        std::vector<event_info> filtered_batch;
        // deal with events
        for (const auto& ev : batch) {
            if (ev.event_type == 1 || ev.event_type == 2) {
                // invalid event check due to preemption
                bool valid = (process_current_task[ev.process_id] == ev.task_id &&
                              global_time == task_expected_next_event_time[ev.task_id]);
                if (!valid) continue;
            }

            if (ev.event_type == 1) {
                // after checkpoint: reschedule
                task_completed_checkpoints[ev.task_id]++;
                reSchedule(ev.task_id, ev.process_id);
            } else if (ev.event_type == 2) {
                // task finished: calculate objective
                deallocate_resources(task_db.at(ev.task_id));
                process_current_task[ev.process_id] = -1;
                task_current_process[ev.task_id] = -1;

                int T_i = global_time - task_arrive_time[ev.task_id];
                const auto& ti = task_db.at(ev.task_id);
                int t_i = ti.per_checkpoint_time;
                int c_i = task_total_checkpoints[ev.task_id];
                int W_i = ti.significance;
                // std::cerr << "Task " << ev.task_id << " finished at " << global_time << ", T_i=" << T_i << "\n";
                total_objective += 1.0 * W_i * T_i / (t_i * c_i);
                cnt_completed_tasks++;

                task_db.erase(ev.task_id);
                task_total_checkpoints.erase(ev.task_id);
                task_completed_checkpoints.erase(ev.task_id);
                task_arrive_time.erase(ev.task_id);
                task_expected_next_event_time.erase(ev.task_id);
                task_has_arrived.erase(ev.task_id);
                task_current_process.erase(ev.task_id);
            } else if (ev.event_type == 3) {
                task_has_arrived[ev.task_id] = true;
            }

            filtered_batch.push_back(ev);
        }

        // provoke user-defined event handler
        for (const auto& ev : filtered_batch) {
            ::Event(global_time, ev);
        }
    }
}

int main(int argc, char** argv) {
    // parse files
    char* test_data_file = argc > 1 ? argv[1] : (char*)"../samples/sample_01.in";
    char* baseline_objective_file = argc > 2 ? argv[2] : (char*)"../samples/baseline_sample_01.in";
    char* score_output_file = argc > 3 ? argv[3] : (char*)"./score.txt";

    // initialize simulation parameters
    freopen(test_data_file, "r", stdin);
    std::cin >> N >> K >> M;

    process_current_task.assign(N, -1);
    used_gpu = used_mem = 0;
    task_db.clear();
    task_current_process.clear();
    task_total_checkpoints.clear();
    task_completed_checkpoints.clear();
    task_arrive_time.clear();
    task_expected_next_event_time.clear();
    while (!event_queue.empty()) event_queue.pop();
    cnt_completed_tasks = 0;
    total_objective = 0.0;
    global_time = 0;

    Init(N, K, M);

    int task_cnt;
    std::cin >> task_cnt;
    for (int i = 1; i <= task_cnt; i++) {
        int arrival_time;
        std::cin >> arrival_time;

        int task_id, gpu_demand, memory_demand, per_checkpoint_time, significance;
        std::cin >> task_id >> gpu_demand >> memory_demand >> per_checkpoint_time >> significance;
        task_info t{task_id, gpu_demand, memory_demand, per_checkpoint_time, significance};

        int total_checkpoints;
        std::cin >> total_checkpoints;

        add_task(arrival_time, t, total_checkpoints);
    }

    // input baseline objective
    fclose(stdin);
    freopen(baseline_objective_file, "r", stdin);
    double baseline_objective;
    std::cin >> baseline_objective;

    freopen(score_output_file, "w", stdout);
    run_simulation();

    if (cnt_completed_tasks < task_cnt) {
        std::cout << "Score: 0.0\n";
        std::cerr << "Error: Not all tasks completed. Completed " << cnt_completed_tasks << " out of " << task_cnt << "\n";
        return 0;
    }

    std::cerr << "Objective: " << total_objective << "\n";
    std::cout << std::fixed << std::setprecision(2) << "Score: " << 15.0 * std::min(0.95 * baseline_objective / total_objective, 1.0) << "\n";
    return 0;
}