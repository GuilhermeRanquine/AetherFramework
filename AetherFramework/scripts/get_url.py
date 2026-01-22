import atlasopenmagic as atom

atom.set_release('2020e-13tev')
urls = atom.get_urls(['361106'])

print(urls[0])