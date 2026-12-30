import random

def calculate_percentage(score, total):
    """حساب النسبة المئوية للدرجة"""
    return (score / total * 100) if total > 0 else 0

def get_grade_status(score, total):
    """تحديد التقدير بناءً على النتيجة"""
    perc = calculate_percentage(score, total)
    if perc >= 90: return "ممتاز"
    if perc >= 75: return "جيد جداً"
    if perc >= 50: return "مقبول"
    return "راسب"

def clean_text(text):
    return text.strip().lower()

def compare_ans(u_ans, c_ans):
    return clean_text(u_ans) == clean_text(c_ans)

def check_name(name):
    return bool(name.strip())

def get_first_hint(correct_answer):
    return correct_answer[0] if correct_answer else ""

def get_performance_msg(score, total):

    perc = calculate_percentage(score, total)
    if perc >= 90: return "أداء رائع! انت نجم زويل الحقيقي!"
    if perc >= 75: return "كويس جداً! كمل على كده!"
    return "يا خسارة.. راجع نفسك شوية!"