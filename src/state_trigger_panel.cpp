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
  pub_start_ = node_->create_publisher<std_msgs::msg::String>("/state_trigger/start", 10);
  pub_resume_ = node_->create_publisher<std_msgs::msg::String>("/state_trigger/resume", 10);
}

void StateTriggerPanel::onStartClicked()
{
  auto msg = std_msgs::msg::String();
  msg.data = "start";
  pub_start_->publish(msg);
}

void StateTriggerPanel::onResumeClicked()
{
  auto msg = std_msgs::msg::String();
  msg.data = "resume";
  pub_resume_->publish(msg);
}

}

PLUGINLIB_EXPORT_CLASS(state_trigger_panel::StateTriggerPanel, rviz_common::Panel)
