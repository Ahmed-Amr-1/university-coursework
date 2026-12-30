from services.auth_service import AuthService

class FakeUsers:
    def __init__(self):
        self.users = {}

    def get_user_by_email(self, email):
        return self.users.get(email)

    def create_user(self, name, email, password):
        assert email not in self.users
        self.users[email] = name
        return True

def test_registration():
    users = FakeUsers()
    service = AuthService(users)
    assert service.register(" Ahmed ", " A@campus.example ", "demo") is None
    assert users.users == {"a@campus.example": "Ahmed"}

def test_invalid_email():
    service = AuthService(None)
    for email in ["a@outside.example", "@campus.example", "a@b@campus.example", "a@campus.example.example"]:
        assert service.register("Ahmed", email, "demo") == "Use your university email"

def test_duplicate():
    users = FakeUsers()
    users.users["a@campus.example"] = "Ahmed"
    assert AuthService(users).register("Ali", "a@campus.example", "demo") == "Email already exists"
