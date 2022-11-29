function mirror(url)
      return url:gsub("github.com", "ghproxy.com/https://github.com")
end
