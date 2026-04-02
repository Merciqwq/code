import matplotlib.pyplot as plt
import numpy as np

# 修复 macOS 中文字体乱码
plt.rcParams['font.sans-serif'] = ['Arial Unicode MS', 'Heiti TC', 'SimHei']
plt.rcParams['axes.unicode_minus'] = False

# ---------------------- 图表1：大学生就业意向分布（饼图）----------------------
fig, ax = plt.subplots(figsize=(8, 8))
job_intention = ['企业就业', '考公/考编', '创业']
job_intention_data = [78, 15, 7]
colors = ['#FF6B6B', '#4ECDC4', '#45B7D1']
ax.pie(job_intention_data, labels=job_intention, autopct='%1.1f%%', colors=colors, startangle=90, textprops={'fontsize': 12})
ax.set_title('大学生就业意向分布', fontsize=16, fontweight='bold', pad=30)
plt.tight_layout()
plt.savefig('1_就业意向分布.png', dpi=300, bbox_inches='tight')
plt.close()

# ---------------------- 图表2：大学生薪资期望分布（柱状图）----------------------
fig, ax = plt.subplots(figsize=(8, 6))
salary_expect = ['6000元以上', '6000元及以下']
salary_expect_data = [60, 40]
colors = ['#9B59B6', '#E67E22']
bars = ax.bar(salary_expect, salary_expect_data, color=colors, alpha=0.8, width=0.6)
ax.set_title('大学生薪资期望分布', fontsize=16, fontweight='bold', pad=30)
ax.set_ylabel('占比（%）', fontsize=12)
ax.set_ylim(0, 70)
# 添加数值标签
for bar, val in zip(bars, salary_expect_data):
    ax.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 1, f'{val}%', 
            ha='center', va='bottom', fontsize=12, fontweight='bold')
plt.tight_layout()
plt.savefig('2_薪资期望分布.png', dpi=300, bbox_inches='tight')
plt.close()

# ---------------------- 图表3：大学生就业地域偏好分布（饼图）----------------------
fig, ax = plt.subplots(figsize=(8, 8))
region_prefer = ['珠三角地区', '其他地区']
region_prefer_data = [70, 30]
colors = ['#1ABC9C', '#F39C12']
ax.pie(region_prefer_data, labels=region_prefer, autopct='%1.1f%%', colors=colors, startangle=90, textprops={'fontsize': 12})
ax.set_title('大学生就业地域偏好分布', fontsize=16, fontweight='bold', pad=30)
plt.tight_layout()
plt.savefig('3_就业地域偏好分布.png', dpi=300, bbox_inches='tight')
plt.close()

# ---------------------- 图表4：大学生职业价值观占比（条形图）----------------------
fig, ax = plt.subplots(figsize=(8, 6))
career_values = ['发展空间', '工作稳定性', '薪资待遇', '其他']
career_values_data = [35, 30, 25, 10]
colors = ['#3498DB', '#E74C3C', '#2ECC71', '#95A5A6']
bars = ax.barh(career_values, career_values_data, color=colors, alpha=0.8)
ax.set_title('大学生职业价值观占比', fontsize=16, fontweight='bold', pad=30)
ax.set_xlabel('占比（%）', fontsize=12)
ax.set_xlim(0, 40)
# 添加数值标签
for bar, val in zip(bars, career_values_data):
    ax.text(bar.get_width() + 0.5, bar.get_y() + bar.get_height()/2, f'{val}%', 
            ha='left', va='center', fontsize=12, fontweight='bold')
plt.tight_layout()
plt.savefig('4_职业价值观占比.png', dpi=300, bbox_inches='tight')
plt.close()

# ---------------------- 图表5：调查对象年级分布（柱状图）----------------------
fig, ax = plt.subplots(figsize=(8, 6))
grade_dist = ['大二', '大三', '其他年级']
grade_dist_data = [45, 40, 15]
colors = ['#8E44AD', '#D35400', '#17A2B8']
bars = ax.bar(grade_dist, grade_dist_data, color=colors, alpha=0.8, width=0.6)
ax.set_title('调查对象年级分布', fontsize=16, fontweight='bold', pad=30)
ax.set_ylabel('占比（%）', fontsize=12)
ax.set_ylim(0, 50)
# 添加数值标签
for bar, val in zip(bars, grade_dist_data):
    ax.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 1, f'{val}%', 
            ha='center', va='bottom', fontsize=12, fontweight='bold')
plt.tight_layout()
plt.savefig('5_调查对象年级分布.png', dpi=300, bbox_inches='tight')
plt.close()

# ---------------------- 图表6：调查对象性别分布（饼图）----------------------
fig, ax = plt.subplots(figsize=(8, 8))
gender_dist = ['男生', '女生']
gender_dist_data = [48, 52]
colors = ['#34495E', '#F8C471']
ax.pie(gender_dist_data, labels=gender_dist, autopct='%1.1f%%', colors=colors, startangle=90, textprops={'fontsize': 12})
ax.set_title('调查对象性别分布', fontsize=16, fontweight='bold', pad=30)
plt.tight_layout()
plt.savefig('6_调查对象性别分布.png', dpi=300, bbox_inches='tight')
plt.close()

print("6张图表已分别生成，文件名按顺序命名，保存在当前脚本所在文件夹！")