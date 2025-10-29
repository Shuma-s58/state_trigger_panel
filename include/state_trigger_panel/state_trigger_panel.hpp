#ifndef STATE_TRIGGER_PANEL_HPP_
#define STATE_TRIGGER_PANEL_HPP_

#include <rclcpp/rclcpp.hpp>
#include <rviz_common/panel.hpp>
#include <std_msgs/msg/string.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <QPushButton>
#include <QVBoxLayout>

namespace state_trigger_panel
{

class StateTriggerPanel : public rviz_common::Panel
{
  Q_OBJECT

public:
  StateTriggerPanel(QWidget * parent = 0);
  virtual void onInitialize();

protected Q_SLOTS:
  void onStartClicked();
  void onResumeClicked();

private:
  QPushButton * start_button_;
  QPushButton * resume_button_;
  rclcpp::Node::SharedPtr node_;
  //rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_start_;
  //rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_resume_;
  rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr start_nav_client_;
  rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr next_wp_client_;
};

}

#endif
