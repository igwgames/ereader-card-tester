const fs = require('fs')
    path = require('path');

module.exports = function (eleventyConfig) {

    // Not ideal, but it will work for CI which is what I care most about.
    fs.copyFileSync(path.join('..', 'README.md'), path.join('src', 'index.md'))

    eleventyConfig.addPassthroughCopy("src/favicon.png");
    eleventyConfig.addPassthroughCopy({ "../gh-images/*": "gh-images/"})
    eleventyConfig.addPassthroughCopy({"src/*.css": ""})


    // Set custom directories for input, output, includes, and data
    return {
        dir: {
            input: "src",
            includes: "_includes",
            data: "_data",
            output: "_site"
        }
    };
};
