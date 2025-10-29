#include "state_trigger_panel/state_trigger_panel.hpp"
#include <rviz_common/display_context.hpp>
#include <pluginlib/class_list_macros.hpp>

namespace state_trigger_panel
{

StateTriggerPanel::StateTriggerPanel(QWidget * parent)
: rviz_common::Panel(parent)
{
  QVBoxLayout * layout = new QVBoxLayout;
  start_button_ = new QPushButton("Start Waypoints Navigation");
  resume_button_ = new QPushButton("Resume Waypoints Navigation");
  
  layout->addWidget(start_button_);
  layout->addWidget(resume_button_);
  setLayout(layout);
  
  connect(start_button_, SIGNAL(clicked()), this, SLOT(onStartClicked()));
  connect(resume_button_, SIGNAL(clicked()), this, SLOT(onResumeClicked()));
}

void StateTriggerPanel::onInitialize()
{
  Panel::onInitialize();
  node_ = getDisplayContext()->getRosNodeAbstraction().lock()->get_raw_node();
  //pub_start_ = node_->create_publisher<std_msgs::msg::String>("/state_trigger/start", 10);
  //pub_resume_ = node_->create_publisher<std_msgs::msg::String>("/state_trigger/resume", 10);
  // サービスクライアントの作成
  start_nav_client_ = node_->create_client<std_srvs::srv::Trigger>(
    "waypoint_manager2/start_wp_nav");
  next_wp_client_ = node_->create_client<std_srvs::srv::Trigger>(
    "waypoint_manager2/next_wp");
}

void StateTriggerPanel::onStartClicked()
{
  //auto msg = std_msgs::msg::String();
  //msg.data = "start";
  //pub_start_->publish(msg);
  RCLCPP_INFO(node_->get_logger(), "Start button clicked");

  // サービスが利用可能か確認
  if (!start_nav_client_->wait_for_service(std::chrono::seconds(1))) {
    RCLCPP_ERROR(node_->get_logger(),
      "Service 'waypoint_manager2/start_wp_nav' is not available");
    return;
  }

  // サービスリクエストを送信
  auto request = std::make_shared<std_srvs::srv::Trigger::Request>();

  auto future = start_nav_client_->async_send_request(request,
    [this](rclcpp::Client<std_srvs::srv::Trigger>::SharedFuture future) {
      try {
        auto response = future.get();
        if (response->success) {
          RCLCPP_INFO(node_->get_logger(),
            "Waypoint navigation started: %s", response->message.c_str());
        } else {
          RCLCPP_WARN(node_->get_logger(),
            "Failed to start navigation: %s", response->message.c_str());
        }
      } catch (const std::exception &e) {
        RCLCPP_ERROR(node_->get_logger(),
          "Service call failed: %s", e.what());
      }
    });
}

void StateTriggerPanel::onResumeClicked()
{
  //auto msg = std_msgs::msg::String();
  //msg.data = "resume";
  //pub_resume_->publish(msg);
  RCLCPP_INFO(node_->get_logger(), "Resume button clicked");
  
  // サービスが利用可能か確認
  if (!next_wp_client_->wait_for_service(std::chrono::seconds(1))) {
    RCLCPP_ERROR(node_->get_logger(), 
      "Service 'waypoint_manager2/next_wp' is not available");
    return;
  }
  
  // サービスリクエストを送信
  auto request = std::make_shared<std_srvs::srv::Trigger::Request>();
  
  auto future = next_wp_client_->async_send_request(request,
    [this](rclcpp::Client<std_srvs::srv::Trigger>::SharedFuture future) {
      try {
        auto response = future.get();
        if (response->success) {
          RCLCPP_INFO(node_->get_logger(), 
            "Next waypoint triggered: %s", response->message.c_str());
        } else {
          RCLCPP_WARN(node_->get_logger(), 
            "Failed to trigger next waypoint: %s", response->message.c_str());
        }
      } catch (const std::exception &e) {
        RCLCPP_ERROR(node_->get_logger(), 
          "Service call failed: %s", e.what());
      }
    });

}
}

PLUGINLIB_EXPORT_CLASS(state_trigger_panel::StateTriggerPanel, rviz_common::Panel)
