#include <rclcpp/rclcpp.hpp>
#include "rubiks_ros/srv/solve_cube.hpp"
#include "rubiks_ros/msg/cube_state.hpp"
#include <visualization_msgs/msg/marker_array.hpp>
#include <visualization_msgs/msg/marker.hpp>

#include "Model/RubiksCubeBitboard.cpp"
#include "Solver/IDAstarSolver.h"

#include <chrono>
#include <sstream>
#include <queue>
#include <cstdlib>
#include <ctime>

using namespace std::placeholders;
using namespace std::chrono_literals;

class RubiksSolverNode : public rclcpp::Node {
private:
    std::string db_path;
    rclcpp::Service<rubiks_ros::srv::SolveCube>::SharedPtr service_;
    rclcpp::Publisher<rubiks_ros::msg::CubeState>::SharedPtr cube_pub_;
    rclcpp::Publisher<visualization_msgs::msg::MarkerArray>::SharedPtr marker_pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    
    RubiksCubeBitboard cube_; 
    std::queue<std::string> move_queue_;
    int idle_ticks_;
public:
    RubiksSolverNode() : Node("rubiks_solver_node"), idle_ticks_(0)
    {
        srand(time(0));

        db_path = "/home/mahin-sanklecha/Downloads/rubiks_ws/src/rubiks_ros/src/Databases/cornerDepth5V1.txt";

        RCLCPP_INFO(this->get_logger(), "Initializing IDA* Solver and loading Pattern Databases...");

        service_ = this->create_service<rubiks_ros::srv::SolveCube>(
            "solve_rubiks_cube",
            std::bind(&RubiksSolverNode::handle_solve_request, this, _1, _2)
        );

        cube_pub_ = this->create_publisher<rubiks_ros::msg::CubeState>("/cube_state_str", 10);
        marker_pub_ = this->create_publisher<visualization_msgs::msg::MarkerArray>("/cube_markers", 10);
        
        timer_ = this->create_wall_timer(500ms, std::bind(&RubiksSolverNode::timer_callback, this));

        RCLCPP_INFO(this->get_logger(), "Rubik's Solver Node is Ready! Starting Autonomous Demo Mode.");
        
        trigger_random_solve(rand() % 8 + 5); // Picks a random number of scrambles between 5 and 12
    }

private:
    void trigger_random_solve(int num_shuffles) {
        RubiksCubeBitboard temp_cube;
        while(!move_queue_.empty()) move_queue_.pop();
        cube_ = RubiksCubeBitboard(); 
        auto shuffleMoves = temp_cube.randomShuffleCube(num_shuffles);
        std::string scramble_str = "";
        for (auto move : shuffleMoves) {
            std::string m = temp_cube.getMove(move);
            scramble_str += m + " ";
            move_queue_.push(m); 
        }
        RCLCPP_INFO(this->get_logger(), "Auto-Scrambling %d moves: %s", num_shuffles, scramble_str.c_str());

        auto start_time = std::chrono::high_resolution_clock::now();
        IDAstarSolver<RubiksCubeBitboard, HashBitboard> idaStarSolver(temp_cube, db_path);
        auto solve_moves = idaStarSolver.solve();
        auto end_time = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> duration = end_time - start_time;

        for (auto move : solve_moves) {
            move_queue_.push(temp_cube.getMove(move));
        }
        RCLCPP_INFO(this->get_logger(), "Calculated solution in %.2f ms (%zu moves). Animating...", duration.count(), solve_moves.size());
    }

    void timer_callback() {
        if (!move_queue_.empty()) {
            idle_ticks_ = 0;
            std::string move = move_queue_.front();
            move_queue_.pop();
            applyMove(cube_, move);
        } else {
            idle_ticks_++;
            if (idle_ticks_ > 6) {
                RCLCPP_INFO(this->get_logger(), "--- Starting Next Demo ---");
                int random_shuffles = rand() % 8 + 5; 
                trigger_random_solve(random_shuffles);
            }
        }

        auto markers = generateCubeMarkers(cube_);
        marker_pub_->publish(markers);
    }

    void setColor(visualization_msgs::msg::Marker& marker, RubiksCube::COLOR color) {
        marker.color.a = 1.0;
        switch(color) {
            case RubiksCube::COLOR::WHITE:  marker.color.r = 1.0; marker.color.g = 1.0; marker.color.b = 1.0; break;
            case RubiksCube::COLOR::YELLOW: marker.color.r = 1.0; marker.color.g = 1.0; marker.color.b = 0.0; break;
            case RubiksCube::COLOR::RED:    marker.color.r = 1.0; marker.color.g = 0.0; marker.color.b = 0.0; break;
            case RubiksCube::COLOR::ORANGE: marker.color.r = 1.0; marker.color.g = 0.5; marker.color.b = 0.0; break;
            case RubiksCube::COLOR::BLUE:   marker.color.r = 0.0; marker.color.g = 0.0; marker.color.b = 1.0; break;
            case RubiksCube::COLOR::GREEN:  marker.color.r = 0.0; marker.color.g = 1.0; marker.color.b = 0.0; break;
        }
    }

    visualization_msgs::msg::MarkerArray generateCubeMarkers(const RubiksCubeBitboard& cube) {
        visualization_msgs::msg::MarkerArray marker_array;
        int id = 0; float scale = 0.9; float offset = 1.0;

        auto addSticker = [&](int face, int row, int col, float x, float y, float z, float sx, float sy, float sz) {
            visualization_msgs::msg::Marker marker;
            marker.header.frame_id = "map";
            marker.header.stamp = this->now();
            marker.ns = "rubiks_cube";
            marker.id = id++;
            marker.type = visualization_msgs::msg::Marker::CUBE;
            marker.action = visualization_msgs::msg::Marker::ADD;
            
            marker.pose.position.x = x; marker.pose.position.y = y; marker.pose.position.z = z;
            marker.pose.orientation.w = 1.0;
            marker.scale.x = sx; marker.scale.y = sy; marker.scale.z = sz;
            
            setColor(marker, cube.getColor(static_cast<RubiksCube::FACE>(face), row, col));
            marker_array.markers.push_back(marker);
        };

        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                addSticker(0, row, col, (col-1)*offset, (1-row)*offset, 1.5*offset, scale, scale, 0.1);
                addSticker(1, row, col, -1.5*offset, (1-col)*offset, (1-row)*offset, 0.1, scale, scale);
                addSticker(2, row, col, (col-1)*offset, -1.5*offset, (1-row)*offset, scale, 0.1, scale);
                addSticker(3, row, col, 1.5*offset, (col-1)*offset, (1-row)*offset, 0.1, scale, scale);
                addSticker(4, row, col, (1-col)*offset, 1.5*offset, (1-row)*offset, scale, 0.1, scale);
                addSticker(5, row, col, (col-1)*offset, (row-1)*offset, -1.5*offset, scale, scale, 0.1);
            }
        }
        return marker_array;
    }

    void applyMove(RubiksCubeBitboard &cube, const std::string &move) {
        if (move == "U") cube.u(); else if (move == "U'") cube.uPrime(); else if (move == "U2") cube.u2();
        else if (move == "D") cube.d(); else if (move == "D'") cube.dPrime(); else if (move == "D2") cube.d2();
        else if (move == "L") cube.l(); else if (move == "L'") cube.lPrime(); else if (move == "L2") cube.l2();
        else if (move == "R") cube.r(); else if (move == "R'") cube.rPrime(); else if (move == "R2") cube.r2();
        else if (move == "F") cube.f(); else if (move == "F'") cube.fPrime(); else if (move == "F2") cube.f2();
        else if (move == "B") cube.b(); else if (move == "B'") cube.bPrime(); else if (move == "B2") cube.b2();
    }

    void handle_solve_request(
        const std::shared_ptr<rubiks_ros::srv::SolveCube::Request> request,
        std::shared_ptr<rubiks_ros::srv::SolveCube::Response> response)
    {
        RubiksCubeBitboard temp_cube; 
        while(!move_queue_.empty()) move_queue_.pop();
        cube_ = RubiksCubeBitboard();
        idle_ticks_ = 0; // Reset idle timer

        if (!request->custom_scramble.empty()) {
            std::stringstream ss(request->custom_scramble);
            std::string move;
            while (ss >> move) {
                applyMove(temp_cube, move);
                move_queue_.push(move);
            }
        } else {
            auto shuffleMoves = temp_cube.randomShuffleCube(request->shuffle_count);
            for (auto move : shuffleMoves) {
                move_queue_.push(temp_cube.getMove(move));
            }
        }

        IDAstarSolver<RubiksCubeBitboard, HashBitboard> idaStarSolver(temp_cube, db_path);
        auto solve_moves = idaStarSolver.solve();

        for (auto move : solve_moves) {
            std::string move_str = temp_cube.getMove(move);
            response->solution_moves.push_back(move_str);
            move_queue_.push(move_str); 
        }
        RCLCPP_INFO(this->get_logger(), "Manual Request Processed. Animating...");
    }
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<RubiksSolverNode>());
    rclcpp::shutdown();
    return 0;
}