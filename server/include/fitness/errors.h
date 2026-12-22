#pragma once
#include <stdexcept>
#include <string>

namespace fitness {
class DomainError : public std::runtime_error { public: using std::runtime_error::runtime_error; };
class ValidationError final : public DomainError { public: using DomainError::DomainError; };
class NotFoundError final : public DomainError { public: using DomainError::DomainError; };
class ConflictError final : public DomainError { public: using DomainError::DomainError; };
}
