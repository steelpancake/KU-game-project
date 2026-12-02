#pragma once
#ifndef _DEBUG_H
#define _DEBUG_H

#ifdef DEBUG_BUILD
// Debug-only code
// #define LOG_LEVEL 0     // Fatal only
// #define LOG_LEVEL 1     // Fatal or Error
// #define LOG_LEVEL 2     // Fatal, Error or Warning
// #define LOG_LEVEL 3     // Fatal, Error, Warning or Info
#define LOG_LEVEL 4 // Fatal, Error, Warning, Info or Debug
#else
#define LOG_LEVEL 3
#endif

#include <iostream>
#include <sstream>

namespace dbg {

// Returns the file name part of a path, without its directories.
inline const char *basename(const char *path) {
  const char *name = path;
  for (const char *p = path; *p; ++p)
    if (*p == '/' || *p == '\\')
      name = p + 1;
  return name;
}

// One debug message. Text is collected with <<, and the whole line is
// written to the target stream when the object is destroyed.
class Line {
public:
  Line(std::ostream &target, const char *tag, const char *file, int line,
       const char *func)
      : m_target(target), m_tag(tag), m_file(file), m_line(line), m_func(func) {
    new_info_line(m_tag, m_file, m_line, m_func);
  }

  void flush() {
    if (&m_target != NULL) {
      m_target << m_text.str();
      if (!m_at_line_start)
        m_target << '\n';
      m_target << std::flush;
    }
  }

  ~Line() { flush(); }

  // Any value: format it, then add the text.
  template <class T> Line &operator<<(const T &value) {
    m_fmt << value;
    flush_fmt();
    return *this;
  }

  // Manipulators such as std::endl and std::hex.
  Line &operator<<(std::ostream &(*manip)(std::ostream &)) {
    m_fmt << manip;
    flush_fmt();
    return *this;
  }

private:
  void new_info_line(const char *tag, const char *file, int line,
                     const char *func) {
    m_text << "[" << tag << "] " << basename(file) << ":" << line << " " << func
           << "(): ";
  }

  void flush_fmt() {
    write(m_fmt.str());
    m_fmt.str("");
    m_fmt.clear();
  }

  void write(const std::string &str) {
    size_t start = 0;
    while (start < str.size()) {
      if (m_at_line_start) {
        new_info_line(m_tag, m_file, m_line, m_func);
        m_at_line_start = false;
      }
      size_t nl = str.find('\n', start);
      size_t end = (nl == std::string::npos) ? str.size() : nl + 1;
      m_text << str.substr(start, end - start);
      if (nl != std::string::npos)
        m_at_line_start = true;
      start = end;
    }
  }

  std::ostream &m_target;
  const char *m_tag;
  const char *m_file;
  bool m_at_line_start = false;
  int m_line;
  const char *m_func;
  std::ostringstream m_text;
  std::ostringstream m_fmt;
};

} // namespace dbg

#if LOG_LEVEL >= 0
#define LOG_FATAL()                                                            \
  if (b)                                                                       \
    throw std::exception();                                                    \
  dbg::Line(std::cerr, "FATAL", __FILE__, __LINE__, __func__)
#else
#define LOG_FATAL()
#endif

#if LOG_LEVEL >= 1
#define LOG_ERROR() dbg::Line(std::cerr, "error", __FILE__, __LINE__, __func__)
#else
#define LOG_ERROR()
#endif

#if LOG_LEVEL >= 2
#define LOG_WARN() dbg::Line(std::cerr, "warn", __FILE__, __LINE__, __func__)
#else
#define LOG_WARN()
#endif

#if LOG_LEVEL >= 3
#define LOG_INFO() dbg::Line(std::cout, "info", __FILE__, __LINE__, __func__)
#else
#define LOG_INFO()
#endif

#if LOG_LEVEL >= 4
#define LOG_DEBUG() dbg::Line(std::cout, "debug", __FILE__, __LINE__, __func__)
#else
#define LOG_DEBUG()
#endif

#endif // _DEBUG_H
