#!/usr/bin/env python3
"""
Extract the text-only contents of the first <code> block that follows "For example" text.
"""

import sys
import requests
from bs4 import BeautifulSoup, NavigableString


def extract_code_example(url):
    """
    Fetch a URL and extract the text content of the first <code> block
    that follows the text "example" (case-insensitive).
    
    Args:
        url: The URL to fetch and parse
        
    Returns:
        The text content of the code block, or None if not found
    """
    try:
        response = requests.get(url, timeout=10)
        response.raise_for_status()
    except requests.RequestException as e:
        print(f"Error fetching URL: {e}", file=sys.stderr)
        return None
    
    soup = BeautifulSoup(response.text, 'html.parser')
    
    # Find "example" text in the page (case-insensitive)
    page_text = soup.get_text()
    if "example" not in page_text.lower():
        return None
    
    # Find the element containing "example"
    for element in soup.find_all(string=True):
        if isinstance(element, NavigableString) and "example" in element.lower():
            # Get the parent element and search for code block in next siblings
            parent = element.parent
            
            # Search through next siblings and their descendants
            current = parent
            while current:
                # Check next siblings
                for sibling in current.find_next_siblings():
                    # Check if sibling is a code block or pre containing code
                    if sibling.name == 'code':
                        return sibling.get_text()
                    if sibling.name == 'pre':
                        code_block = sibling.find('code')
                        if code_block:
                            return code_block.get_text()
                    # Check if sibling contains a code block
                    code_block = sibling.find('code')
                    if code_block:
                        return code_block.get_text()
                
                # Move up to parent and continue searching
                current = current.parent
    
    return None


def main():
    if len(sys.argv) < 2:
        print("Usage: extract_code.py <url>", file=sys.stderr)
        sys.exit(1)
    
    url = sys.argv[1]
    code_content = extract_code_example(url)
    
    if code_content:
        print(code_content)
    else:
        print(f"No code block found after 'example' in {url}", file=sys.stderr)
        sys.exit(1)


if __name__ == "__main__":
    main()
