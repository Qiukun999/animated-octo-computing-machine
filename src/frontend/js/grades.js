// 成绩数据在 localStorage 中使用的键名
const GRADE_STORAGE_KEY = 'personalDevelopmentGrades';

// 当前正在编辑的成绩记录 ID；为空表示新增
let currentGradeId = null;

// 从 localStorage 读取成绩列表，如果数据损坏则自动恢复为空数组
function getGrades() {
    try {
        const storedGrades = localStorage.getItem(GRADE_STORAGE_KEY);
        return storedGrades ? JSON.parse(storedGrades) : [];
    } catch (error) {
        console.error('读取成绩数据失败：', error);
        return [];
    }
}

// 将成绩列表保存到 localStorage
function saveGradesToStorage(grades) {
    localStorage.setItem(GRADE_STORAGE_KEY, JSON.stringify(grades));
}

// 4.0绩点算法：根据百分制成绩换算单科绩点
function calculateGradePoint(score) {
    if (score >= 90) return 4.0;
    if (score >= 85) return 3.7;
    if (score >= 82) return 3.3;
    if (score >= 78) return 3.0;
    if (score >= 75) return 2.7;
    if (score >= 72) return 2.3;
    if (score >= 68) return 2.0;
    if (score >= 64) return 1.5;
    if (score >= 60) return 1.0;
    return 0.0;
}

// 防止用户输入的特殊字符破坏页面结构
function escapeHTML(value) {
    return String(value)
        .replace(/&/g, '&amp;')
        .replace(/</g, '&lt;')
        .replace(/>/g, '&gt;')
        .replace(/"/g, '&quot;')
        .replace(/'/g, '&#039;');
}

// 将数字格式化为固定小数位
function formatNumber(value, digits) {
    return Number(value || 0).toFixed(digits);
}

// 显示页面顶部提示信息
function showAlert(message, type = 'success') {
    const alertBox = document.getElementById('alertBox');
    alertBox.className = `alert alert-${type}`;
    alertBox.textContent = message;

    window.setTimeout(function() {
        alertBox.className = 'alert d-none';
        alertBox.textContent = '';
    }, 2500);
}

// 根据搜索和排序控件得到当前要展示的数据
function getVisibleGrades() {
    const keyword = document.getElementById('keywordInput').value.trim().toLowerCase();
    const sortType = document.getElementById('sortSelect').value;
    const grades = getGrades();

    const filteredGrades = grades.filter(function(grade) {
        const courseName = grade.courseName.toLowerCase();
        const semester = grade.semester.toLowerCase();
        return courseName.includes(keyword) || semester.includes(keyword);
    });

    filteredGrades.sort(function(a, b) {
        if (sortType === 'dateAsc') {
            return a.examDate.localeCompare(b.examDate);
        }
        if (sortType === 'scoreDesc') {
            return b.score - a.score;
        }
        if (sortType === 'scoreAsc') {
            return a.score - b.score;
        }
        if (sortType === 'courseAsc') {
            return a.courseName.localeCompare(b.courseName, 'zh-CN');
        }
        return b.examDate.localeCompare(a.examDate);
    });

    return filteredGrades;
}

// 渲染成绩表格
function renderGradeTable() {
    const tbody = document.getElementById('gradeTableBody');
    const visibleGrades = getVisibleGrades();

    if (visibleGrades.length === 0) {
        tbody.innerHTML = '<tr><td colspan="8" class="text-center text-muted">暂无成绩数据</td></tr>';
        return;
    }

    tbody.innerHTML = visibleGrades.map(function(grade) {
        const gradePoint = calculateGradePoint(grade.score);

        return `
            <tr>
                <td>${escapeHTML(grade.courseName)}</td>
                <td>${escapeHTML(grade.semester)}</td>
                <td>${formatNumber(grade.credit, 1)}</td>
                <td>${formatNumber(grade.score, 1)}</td>
                <td>${formatNumber(gradePoint, 1)}</td>
                <td>${escapeHTML(grade.examDate)}</td>
                <td>${escapeHTML(grade.remark || '-')}</td>
                <td>
                    <button class="btn btn-sm btn-info btn-action" type="button" onclick="editGrade('${grade.id}')">编辑</button>
                    <button class="btn btn-sm btn-danger btn-action" type="button" onclick="deleteGrade('${grade.id}')">删除</button>
                </td>
            </tr>
        `;
    }).join('');
}

// 统计并渲染 GPA、平均分、总学分和课程数量
function renderStatistics() {
    const grades = getGrades();
    const totalCredits = grades.reduce(function(sum, grade) {
        return sum + grade.credit;
    }, 0);
    const weightedGradePoints = grades.reduce(function(sum, grade) {
        return sum + calculateGradePoint(grade.score) * grade.credit;
    }, 0);
    const totalScores = grades.reduce(function(sum, grade) {
        return sum + grade.score;
    }, 0);

    const gpa = totalCredits > 0 ? weightedGradePoints / totalCredits : 0;
    const averageScore = grades.length > 0 ? totalScores / grades.length : 0;

    document.getElementById('currentGPA').textContent = formatNumber(gpa, 2);
    document.getElementById('averageScore').textContent = formatNumber(averageScore, 2);
    document.getElementById('totalCredits').textContent = formatNumber(totalCredits, 1);
    document.getElementById('courseCount').textContent = String(grades.length);
}

// 统一刷新页面数据
function refreshGradePage() {
    renderGradeTable();
    renderStatistics();
}

// 打开新增成绩弹窗
function openAddModal() {
    currentGradeId = null;
    document.getElementById('modalTitle').textContent = '录入成绩';
    document.getElementById('gradeForm').reset();
    document.getElementById('examDate').value = new Date().toISOString().slice(0, 10);
}

// 打开编辑成绩弹窗，并把原有数据回填到表单
function editGrade(id) {
    const grade = getGrades().find(function(item) {
        return item.id === id;
    });

    if (!grade) {
        showAlert('没有找到要编辑的成绩记录', 'warning');
        return;
    }

    currentGradeId = id;
    document.getElementById('modalTitle').textContent = '编辑成绩';
    document.getElementById('gradeId').value = grade.id;
    document.getElementById('courseName').value = grade.courseName;
    document.getElementById('semester').value = grade.semester;
    document.getElementById('credit').value = grade.credit;
    document.getElementById('score').value = grade.score;
    document.getElementById('examDate').value = grade.examDate;
    document.getElementById('remark').value = grade.remark || '';

    new bootstrap.Modal(document.getElementById('gradeModal')).show();
}

// 校验表单并整理成成绩对象
function buildGradeFromForm() {
    const courseName = document.getElementById('courseName').value.trim();
    const semester = document.getElementById('semester').value.trim();
    const credit = Number(document.getElementById('credit').value);
    const score = Number(document.getElementById('score').value);
    const examDate = document.getElementById('examDate').value;
    const remark = document.getElementById('remark').value.trim();

    if (!courseName) {
        showAlert('请填写课程名称', 'warning');
        return null;
    }
    if (!semester) {
        showAlert('请填写学期', 'warning');
        return null;
    }
    if (!Number.isFinite(credit) || credit <= 0 || credit > 20) {
        showAlert('学分必须是0到20之间的数字', 'warning');
        return null;
    }
    if (!Number.isFinite(score) || score < 0 || score > 100) {
        showAlert('成绩必须是0到100之间的数字', 'warning');
        return null;
    }
    if (!examDate) {
        showAlert('请选择考核日期', 'warning');
        return null;
    }

    return {
        id: currentGradeId || String(Date.now()),
        courseName: courseName,
        semester: semester,
        credit: credit,
        score: score,
        examDate: examDate,
        remark: remark,
        updatedAt: new Date().toISOString()
    };
}

// 保存新增或编辑后的成绩
function saveGrade() {
    const grade = buildGradeFromForm();
    if (!grade) {
        return;
    }

    const grades = getGrades();
    const existingIndex = grades.findIndex(function(item) {
        return item.id === grade.id;
    });

    if (existingIndex >= 0) {
        grades[existingIndex] = grade;
    } else {
        grades.push(grade);
    }

    saveGradesToStorage(grades);
    refreshGradePage();

    const modal = bootstrap.Modal.getInstance(document.getElementById('gradeModal'));
    if (modal) {
        modal.hide();
    }

    showAlert('成绩保存成功');
}

// 删除指定成绩记录
function deleteGrade(id) {
    if (!confirm('确定要删除这条成绩记录吗？')) {
        return;
    }

    const grades = getGrades().filter(function(grade) {
        return grade.id !== id;
    });

    saveGradesToStorage(grades);
    refreshGradePage();
    showAlert('成绩删除成功');
}

// 清空全部成绩记录
function clearAllGrades() {
    if (!confirm('确定要清空全部成绩数据吗？此操作只会影响当前浏览器。')) {
        return;
    }

    saveGradesToStorage([]);
    refreshGradePage();
    showAlert('全部成绩已清空');
}

// 页面加载完成后绑定事件并渲染数据
document.addEventListener('DOMContentLoaded', function() {
    document.getElementById('keywordInput').addEventListener('input', renderGradeTable);
    document.getElementById('sortSelect').addEventListener('change', renderGradeTable);
    refreshGradePage();
});
